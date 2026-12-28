import {optionsRoute} from '../../tools/menu_input.mjs';
import {mainMenuRun} from '../../tools/hud_snapshot.mjs';

// Only served on the disposable settings acceptance origin. Use the real
// player Worker, sound service and profile, without substituting a template.
export function settingsTrial(w,layout,settings,target) {
  const revision=settings.revision;
  const restored=!!settings.existingIni;
  const route=optionsRoute(w,layout.regions.heap,true,restored);
  let frames=0,draws=0,plays=0;
  const submit=target.drawIndexed;
  target.drawIndexed=packet=>{
    const result=submit(packet);
    if (!result) {
      route.draw(frames+1,packet);
      draws++;
    }
    return result;
  };
  return {driver:route.driver,voice(event) {
    if (event.type==='play' && event.pcm?.byteLength && event.volume>-10000) plays++;
  },observe(rt,batchStats) {
    const ready=mainMenuRun(rt.guest,layout.regions.heap);
    const submit=target.present;
    target.present=()=>{
      const result=submit();
      if (!result) {
        if (!route.result.returned && draws && ready()) {
          route.present(rt,++frames,draws);
          if (route.result.returned) {
            const {calls,glyphs,bGeneralSubtitles}=route.result;
            postMessage({settingsResult:{revision,restored,frames,calls,glyphs,bGeneralSubtitles,plays,
              ...batchStats?.(),savedRevision:settings.revision}});
          }
        } else if (!route.result.returned && frames) throw Error('interrupted player menu');
        draws=0;
      }
      return result;
    };
  }};
}
