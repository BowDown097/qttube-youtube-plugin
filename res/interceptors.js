// this script is run at documentStart, so we can define params globally too
const params = new URLSearchParams(document.location.search);
const wantAdblock = params.get("adblock") === "1";

/******************** AD INTERCEPTION HELPERS ********************/
// courtesy of https://github.com/Maximilian-Maag/omarchy-qutebrowser/blob/master/userscripts/youtube-adblock.js
const AD_FIELDS = [
    "adPlacements", "playerAds", "adSlots", "adBreakHeartbeatParams",
    "playerLegacyDesktopWatchAdsRenderer", "adBreakParams", "adParams",
    "clientSideAdBreakParams", "adBreakServiceRenderer", "playerAdParams", "adThrottled",
    "adSignalsInfo", "adBreakHeartbeatParams2", "playerAdParamsRenderer"
];
const PLAYER_ENDPOINT_RE = /\/youtubei\/v1\/(player|next|reel\/reel_watch_sequence|guide)|get_video_info/;

function walkAds(node, depth) {
    if (!node || typeof node !== "object" || depth > 12)
        return;

    if (Array.isArray(node)) {
        for (const val of node)
            walkAds(val, depth + 1);
        return;
    }

    for (const field of AD_FIELDS) {
        if (Object.prototype.hasOwnProperty.call(node, field)) {
            try {
                delete node[field];
            } catch (e) {
                node[field] = undefined;
            }
        }
    }

    for (const property in node)
        if (Object.prototype.hasOwnProperty.call(node, property))
            walkAds(node[property], depth + 1);
}

function stripAds(obj) {
    try {
        walkAds(obj, 0);
    } catch (e) {}
    return obj;
}

function stripRequestAds(text) {
    if (typeof text !== "string" || text.length < 2)
        return null;

    const head = text.trim().charAt(0);
    if (head !== '{' && head !== '[')
        return null;

    try {
        return JSON.stringify(stripAds(JSON.parse(text)));
    } catch (e) {
        return null;
    }
}

function patchJson(textOrObj) {
    try {
        const obj = typeof textOrObj === "string" ? JSON.parse(textOrObj) : textOrObj;
        stripAds(obj);
        return typeof textOrObj === "string" ? JSON.stringify(obj) : obj;
    } catch (e) {
        return textOrObj;
    }
}

function stripXhr(xhr, body, args) {
    if (typeof body === "string") {
        const bodyClean = stripRequestAds(body);
        if (bodyClean !== null)
            args[0] = bodyClean;
    }

    let done = false;
    xhr.addEventListener("readystatechange", () => {
        if (done || xhr.readyState !== 4)
            return;
        done = true;

        try {
            if (xhr.responseType === "json") {
                stripAds(xhr.response);
            } else if (xhr.responseType === "" || xhr.responseType === "text") {
                const patched = patchJson(xhr.responseText);

                if (patched !== xhr.responseText) {
                    Object.defineProperty(xhr, "responseText", {
                        configurable: true,
                        get() { return patched; }
                    });
                    Object.defineProperty(xhr, "response", {
                        configurable: true,
                        get() { return patched; }
                    });
                }
            }
        } catch (e) {}
    });
}

/******************** CONFIG INTERCEPTION ********************/
Object.defineProperty(window, "ytcfg", {
    configurable: true,
    set(value) {
        if (value.data_) {
            const config = value.data_.WEB_PLAYER_CONTEXT_CONFIGS.WEB_PLAYER_CONTEXT_CONFIG_ID_EMBEDDED_PLAYER;
            config.disableOrganicUi = false;
        }
        _ytcfg = value;
    },
    get() { return _ytcfg; }
});

/******************** PROXY METHODS ********************/
const _open = XMLHttpRequest.prototype.open;
XMLHttpRequest.prototype.open = function(_method, url) {
    this.__yt_url = url;
    return _open.apply(this, arguments);
};

const _send = XMLHttpRequest.prototype.send;
XMLHttpRequest.prototype.send = function(body) {
    if (!this.__yt_url)
        return _send.apply(this, arguments);

    try {
        if (typeof body === "string" && this.__yt_url.includes("/youtubei/v1/player")) {
            const obj = JSON.parse(body);
            if (obj.videoId) {
                // without contentCheckOk and racyCheckOk set to true,
                // the user will get an error along the lines of
                // "This content is inappropriate for some users"
                // and will not be able to continue beyond that point.
                obj.contentCheckOk = true;
                obj.racyCheckOk = true;
                arguments[0] = JSON.stringify(obj);
            }
        }

        if (wantAdblock && PLAYER_ENDPOINT_RE.test(this.__yt_url))
            stripXhr(this, body, arguments);
    } catch (e) {}

    return _send.apply(this, arguments);
};

if (wantAdblock) {
    const _parse = JSON.parse;
    JSON.parse = function(...args) {
        return stripAds(_parse.apply(this, args));
    };

    const _fetch = window.fetch;
    window.fetch = function(input, init) {
        const url = typeof input === "string" ? input : input?.url || '';

        if (PLAYER_ENDPOINT_RE.test(url) && typeof init?.body === "string") {
            const reqClean = stripRequestAds(init.body);
            if (reqClean !== null)
                init = Object.assign({}, init, { body: reqClean });
        }

        const p = _fetch.call(this, input, init);
        if (PLAYER_ENDPOINT_RE.test(url)) {
            return p.then(resp => {
                try {
                    return resp.clone().text().then(txt => {
                        const mod = patchJson(txt);
                        if (mod === txt)
                            return resp;
                        return new Response(mod, {
                            status: resp.status,
                            statusText: resp.statusText,
                            headers: resp.headers
                        });
                    }).catch(() => resp);
                } catch (e) { return resp; }
            });
        }

        return p;
    };
}
