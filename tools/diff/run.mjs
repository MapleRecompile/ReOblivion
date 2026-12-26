import { readFileSync } from "node:fs";

const tests = JSON.parse(readFileSync(0, "utf8"));
const { instance } = await WebAssembly.instantiate(readFileSync(process.argv[2]));
const wasm = instance.exports;
wasm._initialize?.();
const regs = new Uint32Array(wasm.memory.buffer, wasm.registers(), 16);
const pages = tests.pages.map(p => Buffer.from(wasm.memory.buffer, wasm.guest() + p, 4096));
for (const { pc, initial, memory } of tests.cases) {
    regs.set(initial);
    for (const [i, page] of pages.entries()) page.set(Buffer.from(memory[i], "base64"));
    try {
        wasm.evaluate(pc);
        console.log(JSON.stringify({ regs: [...regs], memory: pages.map(p => p.toString("base64")) }));
    } catch (error) {
        console.log(JSON.stringify({ trap: String(error) }));
    }
}
