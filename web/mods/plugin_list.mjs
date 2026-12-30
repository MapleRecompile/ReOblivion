import {relative} from '../vfs/readonly.mjs';

export const listLimit=128*1024;
const base='oblivion.esm';

// This is the classic game's activation list, without newer games' asterisks.
// Preserve spaces inside names. Never turn an unsafe path into a basename.
function parse(text) {
  if (typeof text!=='string' || text.length>listLimit || new TextEncoder().encode(text).length>listLimit)
    throw Error('Plugins.txt exceeds 128 KiB.');
  if (/[\x00-\x08\x0b\x0c\x0e-\x1f\x7f]|\r(?!\n)/.test(text))
    throw Error('Use plain text with CRLF or LF line endings for Plugins.txt.');
  const lines=text.replace(/^\ufeff/,'').split(/\r?\n/);
  const seen=new Map(),names=[],duplicates=[];
  for (const [i,line] of lines.entries()) {
    if (/^[ \t]*([#;]|$)/.test(line)) continue;
    try {
      if (!/^[ -~]+\.es[mp]$/i.test(line) || /^[ *]/.test(line) || relative(line).includes('/'))
        throw Error();
    } catch {
      throw Error('Line '+(i+1)+' must contain an ASCII plugin filename without paths, asterisks or leading or trailing spaces.');
    }
    const key=line.toLowerCase();
    if (seen.has(key)) duplicates.push(line+' (lines '+seen.get(key)+' and '+(i+1)+')');
    else {
      seen.set(key,i+1);
      names.push(line);
    }
    if (names.length+duplicates.length>255) throw Error('Plugins.txt exceeds 255 entries.');
  }
  if (!names.length) throw Error('The plugin list is empty.');
  const addedBase=!seen.has(base);
  if (addedBase) names.unshift('Oblivion.esm');
  if (names.length>255) throw Error('Enable up to 255 plugins, including Oblivion.esm.');
  if (names[0].toLowerCase()!==base) throw Error('Oblivion.esm must be first in the list.');
  return {names:Object.freeze(names),duplicates,addedBase};
}

export function inspectPluginList(text,packages,plugins) {
  const {names,duplicates,addedBase}=parse(text);
  const visible=new Map(plugins.map(p=>[p.key,p]));
  const sources=new Map(),wanted=new Set(names.map(n=>n.toLowerCase()));
  for (const pkg of packages) {
    if (!pkg.report.ready) continue;
    for (const name of pkg.report.plugins) {
      const key=name.toLowerCase();
      if (!wanted.has(key)) continue;
      if (!sources.has(key)) sources.set(key,[]);
      sources.get(key).push(pkg);
    }
  }
  const missing=[],inactive=[],enable=[],overrides=[];
  const disable=plugins.filter(p=>p.enabled && !wanted.has(p.key)).map(p=>p.name);
  const label=p=>p.title+' ('+p.id+')';
  for (const name of names.slice(1)) {
    const key=name.toLowerCase(),plugin=visible.get(key),all=sources.get(key)??[];
    if (!plugin) {
      if (!all.length) missing.push(name);
      else inactive.push(name+' · '+all.map(label).join(', '));
      continue;
    }
    if (!plugin.enabled) enable.push(plugin.name);
    const providers=all.filter(p=>p.enabled);
    if (providers.length>1)
      overrides.push(name+' · '+providers.map(label).join(' → ')+' · Loaded from '+plugin.provider);
  }
  const blocked=!!(missing.length || inactive.length || duplicates.length);
  return {names,addedBase,duplicates,missing,inactive,enable,disable,overrides,blocked};
}

// Export the actual resolved schedule, identical to the virtual Plugins.txt.
// Call only with a successfully preflighted lock, never directly with input.
export function pluginList(lock) {
  return lock.ordered.map(p=>p.name).join('\r\n')+'\r\n';
}
