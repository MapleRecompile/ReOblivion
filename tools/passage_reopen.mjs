// Fresh process, same image and test layer as tools/trace.mjs, no guest execution.
import {createHash} from 'node:crypto';
import {openProbe} from './save_probe.mjs';
import {imageProfile} from './profile_source.mjs';
import {testPlugin} from '../tests/host/test_plugin.mjs';
import {previewPlugins} from '../web/vfs/plugins.mjs';
import {saveDir} from '../web/vfs/profile.mjs';
import {passageHeaders} from './passage_headers.mjs';

const plugin=testPlugin();
const profile=await imageProfile(process.env.REOBLIVION_IMAGE,{layers:[plugin.layer]});
const plan=await previewPlugins(profile.mount,[plugin.name,'Oblivion.esm']);
const probe=await openProbe(process.argv[2],plan,{readOnly:true});
try {
  const digests={},files={};
  for (const leaf of ['autosave.ess','quicksave.ess','autosave.bak','quicksave.bak']) {
    const bytes=probe.saves.read(saveDir+'\\'+leaf);
    if (bytes) {
      files[leaf]=bytes;
      digests[leaf]=createHash('sha256').update(bytes).digest('hex');
    }
  }
  const visible=probe.saves.list().map(r=>r.path.toLowerCase()).sort();
  const quick=probe.loaded.get('quicksave.ess'),auto=probe.loaded.get('autosave.ess');
  if (!quick || !auto || probe.summary().recovered) throw Error('missing or recovered save generation');
  const headers=passageHeaders(files,plan,quick,auto);
  console.log(JSON.stringify({digests,visible,headers,stats:probe.saves.stats(),probe:probe.summary()}));
} finally {
  probe.close();
}
