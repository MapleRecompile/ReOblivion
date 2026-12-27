import unittest
from copy import deepcopy

from tools.trace_escape import encounters, review, tunnel_walk


def walk():
    path=[[i,i*120,0,0] for i in range(61)]

    def door(n,ref):
        return dict(id=ref,down=n,up=n+2,space=[n,n+1],range=110)

    rows=[dict(n=n,open=n>=526,menus=[1001] if n>700 else [1004],
               playerState=0,id=0x272f2,cg=88,mq=84,passive=0,dead=[0]*4,
               amulet=dict(id=0x250a0,count=1),kills=17) for n in (100,526,701)]
    buttons=[dict(i=i,center=[320,100+i*20],hover=i==5,focus=int(i==5)) for i in range(4,8)]
    return path,dict(keys=[[101,True],[700,False]],polls=599,changes=rows,door=door(525,0x66686),
                     exit=door(700,0x4bed7),trail=[dict(n=n) for n in range(100,6501,10)],
                     reached=[dict(n=100+10*i,node=i,x=x,y=y,z=z) for i,x,y,z in path[:-1]],
                     message=dict(n=710,buttons=buttons,callback=0x4f6a10),attacks=[])


class Escape(unittest.TestCase):
    def test_requires_intermediate_door_and_path_order(self):
        path,leg=walk()
        self.assertEqual(tunnel_walk(leg,path)['door']['opened'],526)
        for key in ('door','exit'):
            changed=deepcopy(leg)
            changed[key]['space'].pop()
            with self.assertRaises(ValueError):
                tunnel_walk(changed,path)
        leg['reached'][22]['node']=23
        with self.assertRaises(ValueError):
            tunnel_walk(leg,path)

    def test_review_requires_four_buttons_and_script_callback(self):
        _,leg=walk()
        self.assertEqual(review(leg)['opened'],701)
        for key,value in [('callback',0x4ae820),('buttons',leg['message']['buttons'][:3])]:
            changed=deepcopy(leg)
            changed['message'][key]=value
            with self.assertRaises(ValueError):
                review(changed)
        leg['message']['buttons'][2]['center'][1]=0
        with self.assertRaises(ValueError):
            review(leg)

    def test_passive_rat_cannot_be_targeted_or_killed(self):
        _,leg=walk()
        self.assertEqual(encounters(dict(escape=leg))['killDelta'],0)
        leg['attacks'].append(dict(n=456,id=0x666da,range=70))
        with self.assertRaises(ValueError):
            encounters(dict(escape=leg))
        leg['attacks'].clear()
        leg['changes'][-1]['passive']=2
        with self.assertRaises(ValueError):
            encounters(dict(escape=leg))

    def test_gate_save_precedes_review_and_follows_combat(self):
        from tools.trace_escape import gate_save
        from tools.passage_cache import dungeon_slot
        self.assertEqual(dungeon_slot(gate=True,sewer=True),('gate','escape',13))
        row=dict(id=0x272f2,back=0x28f3e,menus=[1004],key=dict(count=0),mq=84,cg=88,sign=0x1fd91,
                 profession=2098,next=20,active=0x1e724,completed=[10,20],amulet=dict(count=1),
                 items=[],stages=[84],kills=18,player=[3735,2048,6892])
        b=dict(passage=dict(samples=[dict(row,kills=17)]),saveStats=dict(writers=0),
               slots=[dict(quick=True,bytes=10),dict(quick=False,bytes=20)],
               escape=dict(door=dict(up=2050),exit=dict(down=3665),changes=[dict(kills=18)],
                           save=dict(down=3500,up=3502,samples=[dict(row,n=n) for n in (3500,3550,3650)])))
        self.assertEqual(gate_save(b)['bytes'],10)
        for k,v in [('kills',17),('player',[3735,2048,6542]),('menus',[1004,1001]),('mq',88)]:
            changed=deepcopy(b)
            changed['escape']['save']['samples'][2][k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                gate_save(changed)
        b['escape']['exit']['down']=3650
        with self.assertRaises(ValueError):
            gate_save(b)

    def test_exit_click_requires_button_seven_and_menu_close(self):
        from tools.trace_exterior import selection
        _,leg=walk()
        for b in leg['message']['buttons']:
            b.update(hover=b['i']==7,focus=int(b['i']==7))
        leg['message']['cursor']=[320,240]
        leg.update(click=710,result=dict(n=740,button=255))
        leg['changes'].append(dict(leg['changes'][-1],n=740,menus=[1004]))
        self.assertEqual(selection(leg)['button'],7)
        leg['message']['cursor']=[320,200]
        with self.assertRaises(ValueError):
            selection(leg)
        leg['message']['cursor']=[320,240]
        leg['changes'].pop()
        with self.assertRaises(ValueError):
            selection(leg)

    def test_arrival_under_loading_screen_does_not_count_as_exterior_hud(self):
        from tools.trace_exterior import boundary
        _,leg=walk()
        for b in leg['message']['buttons']:
            b.update(hover=b['i']==7,focus=int(b['i']==7))
        leg['message']['cursor']=[320,240]
        leg.update(click=710,result=dict(n=740,button=255))
        row=dict(leg['changes'][-1],n=740,menus=[1004,1007],id=0x5e3d,mq=88,stages=[84,88],
                 x=47073.23,y=82958.086,z=301.77)
        leg['changes'].append(row)
        trace=dict(build=dict(escape=leg,wasmSha256='a'*64,saveProbe=dict(before=[4,13]),sceneSwaps=900,
                              pageReuse=dict(firstUse=dict(pending={}))),stop=dict(reason='unmapped'))
        self.assertEqual(boundary(trace)['arrived'],740)
        self.assertNotIn('exteriorHUD',boundary(trace))
        leg['changes'].append(dict(row,n=800,menus=[1004,1011]))
        self.assertNotIn('exteriorHUD',boundary(trace))
        leg['changes'].append(dict(row,n=810,menus=[1004]))
        self.assertEqual(boundary(trace)['exteriorHUD'],810)
        row['stages']=[84]
        with self.assertRaises(ValueError):
            boundary(trace)

    def test_exterior_move_requires_the_polled_direction_and_release(self):
        from tools.trace_exterior import movement
        step=dict(down=808,up=832,end=852,polls=list(range(808,832)),yaw=0,
                  before=[100,100,301],after=[100,150,294],rest=[100,154,290])
        self.assertEqual(movement(step,800)['forward'],50)
        for change in [dict(interrupted=True),dict(polls=step['polls'][1:]),dict(end=850),dict(up=834),
                       dict(after=[100,100,210]),dict(rest=[100,200,294]),dict(yaw=3.14)]:
            with self.subTest(change=change),self.assertRaises(ValueError):
                movement(step|change,800)

    def test_exit_page_window_excludes_click_and_includes_hud(self):
        from tools.trace_exterior import loading_pages
        counts=[0,0,0,0,0,4,3,2,4,6]
        greatest=dict(present=9,pages=4,files={'mesh':3,'sound':1})
        first=dict(intervals=counts,peak=greatest)
        b=dict(presents=14,startPresent=4,sceneSwaps=8,quest=dict(controlsAt=2),
               pageReuse=dict(pageBytes='0x10000',firstUse=first))
        # Frame 2 is Present 6. Only Presents 7..9 belong in the result.
        self.assertEqual(loading_pages(b,2,5),dict(pageBytes=65536,first=3,last=5,unique=9,
            peak=4,peakAt=5,peakByFile={'mesh':3,'sound':1}))
        greatest.update(present=10,pages=6,files={'mesh':6})
        self.assertNotIn('peakByFile',loading_pages(b,2,5))
        with self.assertRaises(ValueError):
            loading_pages(b,2,7)

    def test_prefetch_training_requires_an_exit_and_a_completed_walk(self):
        from tools.perf.door_demand import pages
        name='data/oblivion - meshes.bsa'
        report=dict(review=dict(click=125,button=7,gate=dict(id='0x0004BED7')),arrived=156,exteriorHUD=260,
                    changes=[dict(n=260,state=dict(cell=0x5e3d,hud=True,loading=False))],
                    loadingPages=dict(first=126,last=260,unique=2,pageBytes=65536),
                    movement=dict(polls=24),doorRanges=[[name,5,1],[name,3,1]])
        self.assertEqual(pages(report,'exterior'),[(name,5),(name,3)])
        for path,key,value in [('review','button',6),('loadingPages','first',125),
                               ('loadingPages','last',259),('loadingPages','unique',3)]:
            bad=deepcopy(report)
            bad[path][key]=value
            with self.assertRaises(ValueError):
                pages(bad,'exterior')
        with self.assertRaises(ValueError):
            pages(report|dict(movement=None),'exterior')

    def test_chrome_samples_both_sides_of_the_exit_and_key_release(self):
        from tools.accept_exterior import check_images
        step=dict(down=269,up=293,end=313)
        data=dict(origin=120,frames=433,intervals=[20000]*44,
                  images=[dict(frame=n,visible=260000,colorBins=55,largestBin=19043,changed=i*1200,programs=42,
                               checked=640*480,returnPC=0x6d22f1) for i,n in enumerate([1,220,389,413,433])])
        self.assertEqual(check_images(data,step),dict(intervals=44,meanMs=20,fps=50,within60=0))
        for key,value in [('frame',414),('programs',0),('changed',0),('checked',100),('returnPC',0)]:
            bad=deepcopy(data)
            bad['images'][3][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_images(bad,step)
        with self.assertRaises(ValueError):
            check_images(data|dict(intervals=[12000]*43),step)

    def test_browser_music_requires_a_running_clock_and_no_underruns(self):
        from tools.accept_exterior import check_audio
        data=dict(clock=dict(state='running',rate=48000,seconds=1),
                  music=dict(packets=3,runs=1,decoded=44100,nonzero=88000,peak=0.7,underruns=0),
                  plays=[dict(frames=119906,rate=44100,channels=2)])
        check_audio(data)
        for part,key,value in [('music','underruns',1),('clock','state','suspended'),('music','nonzero',0)]:
            bad=deepcopy(data)
            bad[part][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_audio(bad)
        with self.assertRaises(ValueError):
            check_audio(data|dict(plays=[]))

    def test_browser_reopens_new_auto_and_preserves_quick_and_previous_auto(self):
        from tools.accept_exterior import check_rotation
        old={'autosave.ess':'a','autosave.bak':'b','quicksave.ess':'q','quicksave.bak':'r'}
        new=old|{'autosave.ess':'new','autosave.bak':'a'}
        write=dict(op='WriteFile',result=1,handle=1234,quick=False,at=0,bytes=100,requested=100,tes4Signature=True)
        close=dict(op='CloseHandle',result=1,handle=1234)
        data=dict(digests=new,sizes={'autosave.ess':100},saveIO=dict(events=[write,close],writes=1))
        checkpoint=dict(saveDigests=old)
        check_rotation(data,checkpoint)
        for name in new:
            bad=deepcopy(data)
            bad['digests'][name]='b'
            with self.subTest(name=name),self.assertRaises(ValueError):
                check_rotation(bad,checkpoint)
        for row,key,value in [(0,'quick',True),(0,'tes4Signature',False),(0,'bytes',80),
                              (1,'result',0),(1,'handle',1235)]:
            bad=deepcopy(data)
            bad['saveIO']['events'][row][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_rotation(bad,checkpoint)

    def test_exterior_phase_wait_is_bounded_and_walk_excludes_loading(self):
        from tools.accept_exterior import check_phases
        ticks=[125,260,269,277,321]
        segments={name:dict(first=a,last=b,ms=20*(b-a),bytes=1234,waitMs=30)
                  for name,a,b in zip(('loading','scene','settle','walk'),ticks,ticks[1:])}
        check_phases(segments,ticks,[20000]*44,5000)
        for key,value in [('first',260),('bytes',8000),('waitMs',900),('ms',801)]:
            bad=deepcopy(segments)
            bad['walk'][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_phases(bad,ticks,[20000]*44,5000)

    def test_exterior_restart_requires_the_rotated_ess_and_real_gameplay(self):
        from tools.accept_exterior import verify_reload
        names=['autosave.ess','autosave.bak','quicksave.ess','quicksave.bak']
        saved=dict(after=[5,13],digests=dict(zip(names,'abcd')),sizes=dict(zip(names,[100,99,98,97])))
        start=[47073,82958,294]
        first=dict(saved,wasmSha256='a'*64,movement=dict(positions=[start]))
        step=dict(down=109,up=133,end=153,polls=list(range(109,133)),yaw=0,before=start,
                  after=[47073,82998,282],rest=[47073,83000,281])
        row=dict(n=0,id=0x5e3d,menus=[1004],playerState=0,stages=[88,90,100],cg=88,mq=100,amulet=dict(count=1))
        notice=dict(active=0x1e724,stage=20,opened=86,click=106,closed=112,clicks=[[106,320,326]])
        d=dict(deepcopy(saved),origin=120,frames=273,entry=0x45ea00,menus=[1004],before=[5,13],firstScene=101,
               leg=dict(changes=[row],exterior=step,hud=0,notice=notice),intervals=[20000]*44,
               phases={k:dict(first=a,last=b,ms=(b-a)*20,bytes=100,waitMs=5)
                       for k,a,b in [('restored',0,101),('settle',101,109),('walk',109,153)]},
               assets=dict(received=350),
               opens=[dict(auto=True,access=0x80000000,creation=3,result=7)],
               saveIO=dict(writes=0,events=[dict(op='ReadFile',at=0,bytes=100,result=1,handle=7),
                                            dict(op='CloseHandle',result=1,handle=7)]),
               images=[dict(frame=n,visible=250000,colorBins=50,largestBin=70000,changed=i*10000,
                            programs=32,checked=640*480,returnPC=0x6d22f1)
                       for i,n in enumerate([86,220,229,253,273])],
               clock=dict(state='running',seconds=1,rate=44100),plays=[dict(loop=True,frames=1000)],
               music=dict(packets=2,runs=1,decoded=1100,nonzero=1100,peak=0.3,underruns=0))
        self.assertEqual(verify_reload(d,first)['autoBytes'],100)
        for path,value in [(('before',0),4),(('opens',0,'auto'),False),(('saveIO','events',0,'at'),1),
                           (('leg','notice','stage'),10),(('leg','changes',0,'stages'),[88,100]),
                           (('leg','changes',0,'id'),0x272f2),(('leg','changes',0,'amulet','count'),0),
                           (('leg','exterior','before',0),47062),(('digests','autosave.bak'),'x'),
                           (('phases','restored','first'),1),(('assets','received'),250),
                           (('saveIO','writes'),1),(('plays',0,'loop'),False)]:
            bad=deepcopy(d)
            part=bad
            for key in path[:-1]:
                part=part[key]
            part[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify_reload(bad,first)

    def test_cross_water_requires_both_boundaries_and_unchanged_saves(self):
        from tools.trace_exterior import crossing
        step=dict(down=109,up=133,end=153,polls=list(range(109,133)),yaw=0,
                  before=[47073,82958,294],after=[47073,82998,282],rest=[47073,83000,281])
        route=dict(start=dict(n=161,id='0x5e3d'),polls=list(range(161,821)),
                   cells=[dict(id=i) for i in (0x5e3d,0x5e3e,0x5e1f)],samples=[],
                   release=dict(n=821),end=845,rest=dict(n=845,id=0x5e1f,x=49300,y=86155))
        leg=dict(exterior=step,crossing=route,hud=0,
                 notice=dict(active='0x1e724',stage=20,opened=86,click=106,closed=112))
        old=dict(wasmSha256='a'*64,saveDigests={'autosave.ess':'x'})
        counts=[0]*980
        counts[296]=3
        build=dict(deepcopy(old),escape=leg,saveProbe=dict(before=[5,13],after=[5,13],recovered=0),
                   sceneSwaps=965,quest=dict(controlsAt=120),pageReuse=dict(pageBytes=65536,firstUse=dict(intervals=counts)))
        trace=dict(build=build,stop=dict(reason='player route collected'))
        result=crossing(trace,old)
        self.assertEqual(result['newPages'],dict(pageBytes=65536,intervals=684,unique=3,peak=3,peakAt=162))
        for key,value in [('cells',route['cells'][::2]),('end',844),('polls',route['polls'][:-1])]:
            bad=deepcopy(trace)
            bad['build']['escape']['crossing'][key]=value
            with self.assertRaises(ValueError):
                crossing(bad,old)
        self.assertNotIn('rest',crossing(dict(build=build,stop=dict(reason='unmapped')),old))
        build['saveDigests']['autosave.ess']='changed'
        with self.assertRaises(ValueError):
            crossing(trace,old)

    def test_browser_water_peak_and_frame_timing_are_relative_to_second_keypress(self):
        from tools.accept_exterior import check_water
        cells=[dict(id=i) for i in (0x5e3d,0x5e3e,0x5e1f)]
        leg=dict(start=dict(n=161,id=0x5e3d),polls=list(range(161,237)),cells=cells,
                 release=dict(n=237),end=261,rest=dict(n=261,id=0x5e1f,x=49300,y=86155))
        travel=dict(phase=dict(first=161,last=261,ms=1090,bytes=65536,waitMs=30),
                    intervals=[10000]*99+[100000],demand=[0,65536]+[0]*98)
        data=dict(travel=travel,leg=dict(crossing=leg),frames=381,origin=120,
                  assets=dict(received=65540),phases=dict(walk=dict(bytes=4)))
        step=dict(end=153)
        result=check_water(data,step)
        self.assertEqual((result['worstAt'],result['peakAt'],result['low1'],result['within60']),(261,163,10,99))
        self.assertEqual((result['peakMs'],result['worstBytes']),(10,0))
        for key,value in [('intervals',[10000]*100),('demand',[0]*99),('demand',[0]*100),
                          ('phase',travel['phase']|dict(waitMs=1200))]:
            bad=deepcopy(data)
            bad['travel'][key]=value
            with self.assertRaises(ValueError):
                check_water(bad,step)

    def test_return_requires_each_xtel_hud_and_correct_target(self):
        from tools.trace_exterior import check_sewer_returns
        cells=[dict(n=154,id=0x5e3d),dict(n=206,id=0x272f2,x=3840,y=2044,z=6895),
               dict(n=297,id=0x5e3d,x=47073,y=82958,z=294)]
        doors=[dict(id=ref,down=n,up=n+2,range=90,space=[n,n+1],arrival=cells[i+1].copy(),loading=n+3,hud=h)
               for i,(n,h,ref) in enumerate([(204,247,0xa395),(295,420,0x4bed7)])]
        route=dict(count=1,cells=cells,doors=doors,end=480,
                   samples=[dict(n=n,id=c['id']) for c,n in zip(cells,[193,287,460])])
        self.assertEqual(check_sewer_returns(route,dict(end=153),480,1)['count'],1)
        del doors[1]['loading']
        self.assertEqual(check_sewer_returns(route,dict(end=153),480,1)['count'],1)
        doors[1]['hud']=299
        route['samples'][2]['n']=339
        route['end']=359
        with self.assertRaises(ValueError):
            check_sewer_returns(route,dict(end=153),359,1)
        doors[1]['hud']=420
        route['samples'][2]['n']=460
        route['end']=480
        for key,value in [('id',0x4bed7),('down',154),('space',[204]),('loading',250),('hud',250),
                          ('arrival',cells[1]|dict(z=6800))]:
            bad=deepcopy(route)
            bad['doors'][0][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_sewer_returns(bad,dict(end=153),480,1)
        with self.assertRaises(ValueError):
            check_sewer_returns(route,dict(end=153),480,2)

    def test_hot_door_autosaves_are_separate_from_continued_and_quick_saves(self):
        from tools.trace_exterior import check_return_saves
        old={'quicksave.ess':'q','quicksave.bak':'b','autosave.ess':'a','autosave.bak':'z'}
        new=old|{'autosave.ess':'outside','autosave.bak':'inside'}
        moves=[dict(op='move',auto=True,backup=True,result=1,swap=n) for n in (20,50)]
        opens=[dict(auto=True,access='0xc0000000',result=i,swap=r['swap']) for i,r in enumerate(moves)]
        events=[]
        for i in range(2):
            write=dict(op='WriteFile',result=1,quick=False,handle=i)
            events.extend([dict(write,at=0,tes4Signature=True,bytes=100+i,requested=100+i),
                           dict(write,at=10,bytes=8,requested=8),dict(handle=i,op='CloseHandle',result=1)])
        io=dict(events=events,writes=4,accepted=217)
        args=[1,[7,13],old,new,moves,opens,io]
        self.assertEqual(check_return_saves(*args),[100,101])
        for i,replacement in [(1,[6,13]),(3,new|{'quicksave.ess':'changed'}),(4,moves[:1]),
                              (5,opens[1:]),(6,io|{'events':events[:-1]})]:
            with self.subTest(i=i),self.assertRaises(ValueError):
                check_return_saves(*args[:i],replacement,*args[i+1:])
        for k,v in [('quick',True),('at',101),('bytes',0),('handle',1)]:
            change=deepcopy(io)
            change['events'][1][k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                check_return_saves(*args[:-1],change)

    def test_browser_rss_includes_only_the_disposable_chrome_subtree(self):
        from tools.accept_exterior import process_tree_rss
        listing='   7 1 300\n  13  12   100\n 12 7 150\n  14 7 25\n 35 1 5000\n'
        self.assertEqual(process_tree_rss(7,listing),dict(rssKiB=575,processes=4))
        with self.assertRaises(ValueError):
            process_tree_rss(999,listing)
