import { readFileSync } from "node:fs";

const { instance: { exports: wasm } } = await WebAssembly.instantiate(readFileSync(process.argv[2]));
wasm._initialize?.();
const state = new Uint32Array(wasm.memory.buffer, wasm.registers(), 24);
const page = Buffer.from(wasm.memory.buffer, wasm.guest() + 0x18000, 4096);
for (const { pc, initial, memory } of JSON.parse(readFileSync(0, "utf8"))) {
    state.set(initial);
    page.set(Buffer.from(memory[0], "base64"));
    try {
        wasm.evaluate(pc);
        console.log(JSON.stringify({ regs: [...state.slice(0, 16)], xmm: [...state.slice(16)],
            memory: [page.toString("base64")] }));
    } catch (error) {
        console.log(JSON.stringify({ trap: String(error) }));
    }
}
