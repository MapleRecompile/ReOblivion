// Input is the exact set of hashes for this run. Ignore stale local files.
import { createHash } from "node:crypto";
import { shaderSpan } from "../../web/host/d3d_shader.mjs";
import { readFileSync, writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { join } from "node:path";
import { execFileSync, spawnSync } from "node:child_process";

const [pipeline, naga, directory] = process.argv.slice(2);
const translator = createRequire(import.meta.url)(pipeline);
const sha256 = bytes => createHash("sha256").update(bytes).digest("hex");
const report = {
    translator: translator.TRANSLATOR_REVISION,
    translatorSha256: sha256(readFileSync(pipeline)),
    naga: execFileSync(naga, ["--version"], { encoding: "utf8" }).trim(),
    shaders: {},
};

for (const hash of JSON.parse(readFileSync(0, "utf8"))) {
    if (!/^[a-f0-9]{64}$/.test(hash)) throw Error("bad shader hash");
    const bytes = readFileSync(join(directory, hash + ".bin"));
    if (bytes.length % 4 || sha256(bytes) !== hash) throw Error("invalid shader " + hash);
    const tokens = new Uint32Array(bytes.length / 4);
    for (let i = 0; i < tokens.length; i++) tokens[i] = bytes.readUInt32LE(i * 4);
    if (shaderSpan(tokens)?.count !== tokens.length) throw Error("D3D9 token span mismatch " + hash);
    const row = report.shaders[hash] = {
        ok: false, notes: [], reflection: null, nonemptyWGSL: false, validated: false,
    };
    try {
        const result = translator.compileShader(tokens);
        row.ok = result.ok === true;
        row.notes = result.notes ?? [];
        row.reflection = result.reflection ?? null;
        row.nonemptyWGSL = Boolean(result.wgsl?.trim());
        if (!row.ok || !row.nonemptyWGSL) {
            row.error = result.error || "empty WGSL";
            continue;
        }
        writeFileSync(join(directory, hash + ".wgsl"), result.wgsl);
        row.wgslSha256 = sha256(result.wgsl);
        const check = spawnSync(naga, ["--stdin-file-path", "test.wgsl"], {
            encoding: "utf8", input: result.wgsl,
        });
        row.validated = check.status === 0;
        if (!row.validated) row.error = check.stderr || check.stdout || String(check.error);
    } catch (error) {
        row.error = String(error);
    }
}
process.stdout.write(JSON.stringify(report));
