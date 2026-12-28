const http = require("http");
const fs = require("fs");
const path = require("path");
const { spawn } = require("child_process");

const PORT = 3000;

const exe = process.platform === "win32"
    ? "smartspell.exe"
    : "./smartspell";

const mime = {
    ".html": "text/html",
    ".css": "text/css",
    ".js": "text/javascript"
};

function runCpp(mode, query, res) {
    const child = spawn(
        path.join(__dirname, exe),
        [],
        { cwd: __dirname }
    );

    let output = "";
    let errorOutput = "";

    child.stdout.on("data", data => {
        output += data.toString();
    });

    child.stderr.on("data", data => {
        errorOutput += data.toString();
    });

    child.on("error", error => {
        if (res.writableEnded) return;

        res.writeHead(500, {
            "Content-Type": "application/json"
        });

        res.end(JSON.stringify({
            error: "C++ program not found. Compile main.cpp first."
        }));
    });

    child.on("close", code => {
        if (res.writableEnded) return;

        res.writeHead(code === 0 ? 200 : 500, {
            "Content-Type": "application/json"
        });

        res.end(
            code === 0
                ? output
                : JSON.stringify({
                    error: "C++ program failed.",
                    details: errorOutput
                })
        );
    });

    child.stdin.write(mode + "\n" + query + "\n");
    child.stdin.end();
}

http.createServer((req, res) => {
    const url = new URL(req.url, `http://${req.headers.host}`);

    if (
        url.pathname === "/api/autocomplete" ||
        url.pathname === "/api/spell"
    ) {
        const mode = url.pathname.endsWith("autocomplete")
            ? "autocomplete"
            : "spell";

        return runCpp(
            mode,
            url.searchParams.get("q") || "",
            res
        );
    }

    const requested = url.pathname === "/"
        ? "index.html"
        : url.pathname.slice(1);

    const publicDir = path.join(__dirname, "public");
    const file = path.resolve(publicDir, requested);

    if (!file.startsWith(publicDir + path.sep) &&
        file !== publicDir) {
        res.writeHead(403);
        return res.end("Forbidden");
    }

    fs.readFile(file, (err, data) => {
        if (err) {
            res.writeHead(404);
            return res.end("Not found");
        }

        res.writeHead(200, {
            "Content-Type":
                mime[path.extname(file)] ||
                "application/octet-stream"
        });

        res.end(data);
    });

}).listen(PORT, () => {
    console.log(`Open http://localhost:${PORT}`);
});