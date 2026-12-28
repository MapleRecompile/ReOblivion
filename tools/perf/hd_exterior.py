"""Apply one resolution to the disposable exterior probe without editing saved settings."""
import json

from tools.analyze.pe import require

SIZES={'1280x720':(1280,720),'1920x1080':(1920,1080)}


def instrument(routes,resolution):
    width,height=SIZES[resolution]
    def replace(name,marker,text):
        mime,read=routes[name]
        source=read().decode()
        require(source.count(marker)==1,'unexpected display hook '+name)
        data=source.replace(marker,text).encode()
        routes[name]=(mime,lambda:data)
    replace('/web/host/d3d9.mjs','const modes=[[640,480],[800,600],[1024,768]];',
            f'const modes=[[640,480],[800,600],[1024,768],[{width},{height}]];')
    replace('/web/vfs/profile.mjs','    return personal.get(id);',f"""    if (id==='display\\0isize w') return '{width}';
    if (id==='display\\0isize h') return '{height}';
    return personal.get(id);""")
    profile=json.loads(routes['/profile'][1]())
    profile['extent']=dict(width=width,height=height)
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    return width*height
