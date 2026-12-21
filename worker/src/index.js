const HTML = `<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>Wii DNSploit — HTTP Test</title>
  <style>
    :root { color-scheme: dark; font-family: system-ui, sans-serif; }
    body { margin: 0; min-height: 100vh; display: grid; place-items: center; background: #090b12; color: #eef1ff; }
    main { width: min(42rem, calc(100% - 3rem)); padding: 2rem; border: 1px solid #343b55; border-radius: 1rem; background: #121727; }
    h1 { margin-top: 0; color: #a99cff; }
    code { color: #b8e4ff; }
  </style>
</head>
<body>
  <main>
    <h1>Wii DNSploit HTTP Test</h1>
    <p>The Cloudflare Worker is responding successfully.</p>
    <p>Endpoint: <code>/http-test/</code></p>
    <p>Health: <a href="/health">/health</a></p>
  </main>
</body>
</html>`;

function json(data, status = 200) {
  return new Response(JSON.stringify(data, null, 2), {
    status,
    headers: {
      "content-type": "application/json; charset=utf-8",
      "cache-control": "no-store",
      "x-content-type-options": "nosniff",
    },
  });
}

export default {
  async fetch(request, env, ctx) {
    const url = new URL(request.url);

    if (request.method !== "GET" && request.method !== "HEAD") {
      return json({ ok: false, error: "method_not_allowed" }, 405);
    }

    if (url.pathname === "/health" || url.pathname === "/health/") {
      return json({
        ok: true,
        service: "wii-dnsploit",
        status: "online",
        timestamp: new Date().toISOString(),
      });
    }

    if (url.pathname === "/http-test" || url.pathname === "/http-test/") {
      return new Response(request.method === "HEAD" ? null : HTML, {
        status: 200,
        headers: {
          "content-type": "text/html; charset=utf-8",
          "cache-control": "no-store",
          "x-content-type-options": "nosniff",
        },
      });
    }

    if (url.pathname === "/") {
      return new Response(
        "Wii DNSploit Worker is online. Try /health or /http-test/.",
        {
          status: 200,
          headers: {
            "content-type": "text/plain; charset=utf-8",
            "cache-control": "no-store",
          },
        },
      );
    }

    return json({ ok: false, error: "not_found", path: url.pathname }, 404);
  },
};
