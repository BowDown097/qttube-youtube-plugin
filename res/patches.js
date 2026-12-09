// bypass embed-specific blocks (i.e. on music videos)
waitForElement("#movie_player .ytp-error").then(function() {
    Object.assign(ytcfg.data_.INNERTUBE_CONTEXT.client, {
        clientName: "TVHTML5",
        clientVersion: "5.20251105",
    });

    const player = document.querySelector("#movie_player");
    player.loadVideoById(ytcfg.data_.PLAYER_VARS.video_id, params.get("t"));
});
