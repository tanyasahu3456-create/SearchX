
const http = require("http");
const fs = require("fs");
const path = require("path");
const { execFile } = require("child_process");

const PORT = 3000;
const BASE = __dirname;
const ENGINE = path.join(BASE, "searchx.exe");
const DATA_FILE = path.join(BASE, "search-data.json");

let popularity = {};
let history = [];

try {
    const saved = JSON.parse(fs.readFileSync(DATA_FILE, "utf8"));
    popularity = saved.popularity || {};
    history = saved.history || [];
} catch {
    saveData();
}

function saveData() {
    fs.writeFileSync(
        DATA_FILE,
        JSON.stringify({ popularity, history }, null, 2)
    );
}

function getSuggestions(query, callback) {
    execFile(ENGINE, ["--suggest", query], { timeout: 3000 },
        (error, stdout) => {
            if (error) return callback(error);

            try {
                const results = JSON.parse(stdout);

                results.forEach(item => {
                    item.frequency += popularity[item.word] || 0;
                });

                results.sort((a, b) =>
                    b.frequency - a.frequency ||
                    a.word.localeCompare(b.word)
                );

                callback(null, results);
            } catch (e) {
                callback(e);
            }
        }
    );
}

const server = http.createServer((req, res) => {
    const url = new URL(req.url, `http://localhost:${PORT}`);

    res.setHeader("Access-Control-Allow-Origin", "*");

    if (url.pathname === "/api/suggest") {
        const query = url.searchParams.get("q") || "";

        if (!/^[a-zA-Z]{1,99}$/.test(query)) {
            res.writeHead(400);
            return res.end(JSON.stringify({ error: "Invalid query" }));
        }

        getSuggestions(query.toLowerCase(), (error, results) => {
            if (error) {
                res.writeHead(500);
                return res.end(JSON.stringify({ error: "Engine error" }));
            }

            res.writeHead(200, {
                "Content-Type": "application/json"
            });

            res.end(JSON.stringify(results));
        });

        return;
    }

    if (url.pathname === "/api/search" && req.method === "POST") {
        let body = "";

        req.on("data", chunk => body += chunk);

        req.on("end", () => {
            try {
                const { word } = JSON.parse(body);
                const query = String(word || "").toLowerCase();

                if (!/^[a-z]{1,99}$/.test(query)) {
                    res.writeHead(400);
                    return res.end(JSON.stringify({ error: "Invalid word" }));
                }

                getSuggestions(query, (error, results) => {
                    if (error) {
                        res.writeHead(500);
                        return res.end(JSON.stringify({ error: "Engine error" }));
                    }

                    const match = results.find(item => item.word === query);

                    if (!match) {
                        res.writeHead(404);
                        return res.end(JSON.stringify({ error: "Word not found" }));
                    }

                    popularity[query] = (popularity[query] || 0) + 1;

                    history = [
                        query,
                        ...history.filter(item => item !== query)
                    ].slice(0, 10);

                    saveData();

                    res.writeHead(200, {
                        "Content-Type": "application/json"
                    });

                    res.end(JSON.stringify({
                        success: true,
                        word: query,
                        popularity: match.frequency + 1,
                        history
                    }));
                });
            } catch {
                res.writeHead(400);
                res.end(JSON.stringify({ error: "Invalid request" }));
            }
        });

        return;
    }

    if (url.pathname === "/api/history") {
        res.writeHead(200, {
            "Content-Type": "application/json"
        });

        res.end(JSON.stringify(history));
        return;
    }

    if (url.pathname === "/api/history/clear" && req.method === "POST") {
        history = [];
        saveData();

        res.writeHead(200, {
            "Content-Type": "application/json"
        });

        res.end(JSON.stringify({ success: true }));
        return;
    }

    const requestedPath = url.pathname === "/"
        ? "index.html"
        : decodeURIComponent(url.pathname.slice(1));

    const allowedFiles = ["index.html", "style.css", "script.js"];

    if (!allowedFiles.includes(requestedPath)) {
        res.writeHead(404);
        return res.end("Not found");
    }

    fs.readFile(path.join(BASE, requestedPath), (error, data) => {
        if (error) {
            res.writeHead(404);
            return res.end("File not found");
        }

        const types = {
            ".html": "text/html",
            ".css": "text/css",
            ".js": "text/javascript"
        };

        res.writeHead(200, {
            "Content-Type": types[path.extname(requestedPath)]
        });

        res.end(data);
    });
});

server.listen(PORT, () => {
    console.log(`SearchX running at http://localhost:${PORT}`);
});
