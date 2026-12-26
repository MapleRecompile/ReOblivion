import assert from "node:assert/strict";
import test from "node:test";
import { validate } from "../tools/analyze/browser_shaders.mjs";

test("missing adapter never yields a pass", async () => {
    const result = await validate([], { requestAdapter: async () => null });
    assert.match(result.unavailable, /adapter/);
});

test("scope, exception and compilation diagnostics stay with their module", async () => {
    let active = false;
    let current;
    let destroyed = false;
    const device = {
        addEventListener() {},
        pushErrorScope(type) {
            assert.equal(type, "validation");
            assert.equal(active, false);
            active = true;
        },
        createShaderModule({ code }) {
            current = code;
            if (code === "throw") throw Error("bad");
            return { getCompilationInfo: async () => ({
                messages: code === "compile" ? [{ type: "error", message: "syntax" }] : [],
            }) };
        },
        async popErrorScope() {
            assert.equal(active, true);
            active = false;
            return current === "scope" ? { message: "scope" } : null;
        },
        queue: { async onSubmittedWorkDone() {} },
        destroy() { destroyed = true; },
    };
    const modules = ["scope", "throw", "compile", "pass"].map((code, i) => [String(i), code]);
    const report = await validate(modules, { requestAdapter: async () => ({ requestDevice: async () => device }) });
    assert.deepEqual(report.rows.map(r => r.errors), [["scope"], ["Error: bad"], ["syntax"], []]);
    assert.equal(active, false);
    assert.equal(destroyed, true);
});
