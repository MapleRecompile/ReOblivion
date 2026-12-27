// Build a standalone report from a packed Chromium run. No game data required.
import {readFile, writeFile} from 'node:fs/promises';
import {dirname, join} from 'node:path';
import {pathToFileURL} from 'node:url';
import {frameMetrics} from './metrics.mjs';

function check(ok, message) {
  if (!ok) throw Error(message);
}

export function summarize(run) {
  const {io,menuFrame,engine}=run;
  const t=io.timeline;
  check(t?.stepMs===100 && t.columns.join(',')==='requestedBytes,arrivedBytes,peakInFlightBytes,reads,cancelledBytes',
    'capture a fresh packed scene sequence with timeline enabled');
  const {bins,loadingUs,elapsedUs}=t;
  check(bins.length===Math.floor(elapsedUs/100000)+1 && loadingUs>=0 && loadingUs<=elapsedUs,
    'timeline duration mismatch');
  let requested=0,arrived=0,peak=0,reads=0,cancelled=0;
  for (const row of bins) {
    check(row.length===5 && row.every(x=>Number.isSafeInteger(x) && x>=0),'invalid bucket');
    const [sent,received,high,count,aborted]=row;
    const before=requested-arrived-cancelled;
    requested+=sent; arrived+=received; cancelled+=aborted; reads+=count;
    const after=requested-arrived-cancelled;
    check(after>=0 && high>=Math.max(before,after) && high<=before+sent,'invalid in-flight volume');
    peak=Math.max(peak,high);
  }
  check(requested===io.requested.bytes && arrived===io.arrived.bytes && requested===arrived+cancelled &&
    peak===io.peakInFlightBytes,'inconsistent transfer totals');
  const {rows,drainUs,endpointsOnly}=menuFrame.scene.sequence;
  // Exclude the first swap's diagnostic copy. The last copy is encoded
  // after the final timestamp, so no copy lies in the measured interval.
  if (endpointsOnly) check(rows.length>=3 && rows[0].checked && rows.at(-1).checked &&
    rows.at(-1).changed>0 && rows.slice(1,-1).every(r=>!('checked' in r) && !('changed' in r)),
    'invalid endpoint verification');
  check(rows.length>=2,'missing scene frames');
  const frames=rows.map(({atUs,bytes,runUs,waitUs,changed},i)=>{
    check(atUs>=0 && atUs+loadingUs<=elapsedUs && (!i || atUs>rows[i-1].atUs && bytes>=rows[i-1].bytes),
      'invalid scene timestamp or arrival count');
    return {atUs:loadingUs+atUs,bytes,runUs,waitUs,...(changed===undefined?{}:{changed})};
  });
  const measured=endpointsOnly?frames.slice(1):frames;
  const first=measured[0],last=measured.at(-1);
  // This measures Present calls, not scan-out. Keep identical frames in the
  // denominator and report their count separately.
  const metrics=frameMetrics({start:0,end:(last.atUs-first.atUs)/1000,
    frames:{events:measured.map((f,i)=>({present:(f.atUs-first.atUs)/1000,visibleFrame:i}))}});
  const scene={...metrics,frames:measured,drainUs,
    ...(endpointsOnly?{firstSwap:2,endpointChanged:last.changed}:{}),
    changedIntervals:endpointsOnly?null:frames.filter(f=>f.changed>0).length,
    arrivedBytes:last.bytes-first.bytes,runUs:last.runUs-first.runUs,waitUs:last.waitUs-first.waitUs};
  delete scene.newFrames;
  const cache={warmReadBytes:io.warmReadBytes,residentBytes:run.assetCacheBytes,
    disk:run.assetDisk,warmDiskBytes:run.warmDiskBytes};
  return {wasmSha256:engine.wasmSha256,scene,cache,reads,cancelledBytes:cancelled,maxRange:run.maxRange,
    requested:io.requested,arrived:io.arrived,peakInFlightBytes:peak,timeline:t};
}

if (process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const input=process.argv[2];
  check(input,'provide the path to a packed scene report');
  const result=summarize(JSON.parse(await readFile(input,'utf8')));
  const template=await readFile(new URL('frame_network.html',import.meta.url),'utf8');
  const json=JSON.stringify(result).replaceAll('<','\\u003c');
  const prefix=result.scene.firstSwap?`timing-${result.scene.frames.length+1}-`:'';
  await writeFile(join(dirname(input),prefix+'bandwidth.json'),json+'\n');
  await writeFile(join(dirname(input),prefix+'frame-network.html'),template.replace('/*CAPTURE*/',()=>json));
}
