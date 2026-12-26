// Chrome via anonymous pipes, with no debugging port or HTTP server.
import { spawn } from "node:child_process";
import { createHash } from "node:crypto";
import { once } from "node:events";
import { readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { pathToFileURL } from "node:url";

// Sent to the isolated file:// page. No shader text is executed as JS.
export async function validate(modules, gpu = navigator.gpu) {
    if (!gpu) return { unavailable: "WebGPU unavailable" };
    const adapter = await gpu.requestAdapter();
    if (!adapter) return { unavailable: "no WebGPU adapter" };
    const device = await adapter.requestDevice();
    const uncaptured = [];
    device.addEventListener("uncapturederror", e => uncaptured.push(e.error.message));
    const rows = [];
    try {
        for (const [hash, code] of modules) {
            const errors = [];
            let warnings = 0;
            device.pushErrorScope("validation");
            try {
                const module = device.createShaderModule({ code, label: hash });
                const info = await module.getCompilationInfo();
                for (const m of info.messages) {
                    if (m.type === "error") errors.push(m.message);
                    if (m.type === "warning") warnings++;
                }
            } catch (error) {
                errors.push(String(error));
            } finally {
                const error = await device.popErrorScope();
                if (error) errors.push(error.message);
            }
            rows.push({ hash, errors, warnings });
        }
        await device.queue.onSubmittedWorkDone();
        return { rows, uncaptured, fallback: adapter.info?.isFallbackAdapter ?? null };
    } finally {
        device.destroy();
    }
}

// One in-flight command at a time. Ignore unsolicited DevTools events.
function connection(child) {
    let seq = 0;
    let buffer = "";
    let pending;
    child.stdio[4].setEncoding("utf8").on("data", chunk => {
        buffer += chunk;
        const messages = buffer.split("\0");
        buffer = messages.pop();
        for (const message of messages) {
            const { id, result, error } = JSON.parse(message);
            if (!pending || id !== seq) continue;
            if (error) pending.reject(Error(error.message));
            else pending.resolve(result);
            pending = undefined;
        }
    });
    child.once("exit", () => pending?.reject(Error("Chrome exited early")));
    child.on("error", error => pending?.reject(error));
    child.stdio[3].on("error", error => pending?.reject(error));
    return (method, params = {}, sessionId) => new Promise((resolve, reject) => {
        if (child.exitCode !== null || child.signalCode) return reject(Error("Chrome stopped"));
        pending = { resolve, reject };
        child.stdio[3].write(JSON.stringify({ id: ++seq, method, params, sessionId }) + "\0");
    });
}

async function run(chrome, directory) {
    const corpus = JSON.parse(readFileSync(join(directory, "shader-corpus.json"), "utf8"));
    const modules = Object.entries(corpus.shaders).map(([hash, result]) => {
        if (!/^[a-f0-9]{64}$/.test(hash) || !result.validated) throw Error("invalid offline result");
        const code = readFileSync(join(directory, hash + ".wgsl"), "utf8");
        if (createHash("sha256").update(code).digest("hex") !== result.wgslSha256)
            throw Error("WGSL digest mismatch");
        return [hash, code];
    });
    const file = join(directory, "test.html");
    writeFileSync(file, '<meta http-equiv="Content-Security-Policy" content="default-src \'none\'">');
    const url = pathToFileURL(file).href;
    const child = spawn(chrome, [
        "--headless=new", "--no-first-run", "--disable-background-networking", "--disable-sync",
        "--host-resolver-rules=MAP * ~NOTFOUND", "--remote-debugging-pipe",
        "--user-data-dir=" + join(directory, "profile"), "about:blank",
    ], { stdio: ["ignore", "ignore", "ignore", "pipe", "pipe"] });
    const closed = once(child, "close").catch(() => {});
    const timeout = setTimeout(() => child.kill("SIGKILL"), 120000);
    const send = connection(child);
    try {
        const { product } = await send("Browser.getVersion");
        const { targetId } = await send("Target.createTarget", { url: "about:blank" });
        const { sessionId } = await send("Target.attachToTarget", { targetId, flatten: true });
        const page = (method, params) => send(method, params, sessionId);
        await page("Page.navigate", { url });
        for (;;) {
            const { result } = await page("Runtime.evaluate", { expression: "location.href" });
            if (result.value === url) break;
            await new Promise(resolve => setTimeout(resolve, 25));
        }
        const { result, exceptionDetails } = await page("Runtime.evaluate", {
            expression: "(" + validate.toString() + ")(" + JSON.stringify(modules) + ")",
            awaitPromise: true, returnByValue: true,
        });
        if (exceptionDetails) throw Error(exceptionDetails.exception?.description || exceptionDetails.text);
        return { product, ...result.value };
    } finally {
        await send("Browser.close").catch(() => child.kill());
        await closed;
        clearTimeout(timeout);
    }
}

if (process.argv[1] && pathToFileURL(process.argv[1]).href === import.meta.url) {
    process.stdout.write(JSON.stringify(await run(...process.argv.slice(2))));
}
