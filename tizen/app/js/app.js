(function (global) {
    "use strict";

    function byId(id) { return document.getElementById(id); }
    function setText(id, value) {
        var node = byId(id);
        if (node) { node.textContent = value; }
    }

    function runDiagnostics() {
        var info = global.OpenGecloudPlatform.inspect();
        var runtime = global.OpenGecloudRuntime;
        setText("platform-chip", info.isTizen ? "SAMSUNG TIZEN" : "DESKTOP PREVIEW");
        setText("diag-platform", info.isTizen ? "Tizen TV " + info.platformVersion : "Not Tizen");
        setText("diag-runtime", info.runtime);
        setText("diag-core", runtime ? "Loaded; official client handles GFN" : (global.OpenGecloudRuntimeState || "Not loaded"));
        setText("diag-gamepad", info.gamepadApi ? "Available" : "Unavailable");
        setText("diag-network", info.online ? "Online" : "Offline");
        setText("diag-display", info.screen);
    }

    function launchOfficialGfn() {
        var info = global.OpenGecloudPlatform.inspect();
        if (!info.isTizen) {
            setText("provider-status", "Tizen TV required");
            setText("status-detail", "The official GFN handoff uses Samsung Tizen's external application control and can only be tested on the TV.");
            return;
        }

        setText("provider-status", "Opening official GFN website…");
        setText("status-detail", "Requesting Samsung Tizen to open play.geforcenow.com in the configured browser. Your TV browser may not meet NVIDIA's supported browser requirements.");
        byId("status-dot").style.background = "#8fc2ff";

        var started = global.OpenGecloudPlatform.launchOfficialGfn(
            function () {
                setText("provider-status", "GFN website launch requested");
                setText("status-detail", "Samsung accepted the external launch request. This does not confirm GFN compatibility or a streaming session.");
            },
            function (message) {
                setText("provider-status", "Could not open GFN");
                setText("status-detail", message + " The TV may not have a browser registered for web links.");
                byId("status-dot").style.background = "#e58b83";
            }
        );

        if (!started) {
            setText("provider-status", "Official GFN handoff unavailable");
            setText("status-detail", "This Tizen runtime does not expose the required external application-control API.");
            byId("status-dot").style.background = "#e58b83";
        }
    }

    function bindControls() {
        byId("connect-button").addEventListener("click", launchOfficialGfn);
        byId("diagnostics-button").addEventListener("click", function () {
            var panel = byId("diagnostics");
            panel.hidden = !panel.hidden;
            if (!panel.hidden) { runDiagnostics(); }
        });

        document.addEventListener("keydown", function (event) {
            var code = event.keyCode || event.which;
            if (code === 37 || code === 38 || code === 39 || code === 40) {
                var buttons = [byId("connect-button"), byId("diagnostics-button")];
                var current = buttons.indexOf(document.activeElement);
                var next = (current < 0 || code === 39 || code === 40) ? 1 : 0;
                buttons[next].focus();
                event.preventDefault();
                return;
            }
            if (code === 10009 || code === 461 || event.key === "Escape" || event.key === "Back") {
                if (!byId("diagnostics").hidden) {
                    byId("diagnostics").hidden = true;
                    event.preventDefault();
                    return;
                }
                if (global.OpenGecloudPlatform.exit()) { event.preventDefault(); }
            }
        });

        global.addEventListener("online", runDiagnostics);
        global.addEventListener("offline", runDiagnostics);
        global.addEventListener("gamepadconnected", function () { setText("diag-gamepad", "Connected"); });
        global.addEventListener("gamepaddisconnected", function () { setText("diag-gamepad", "Available, no controller connected"); });
    }

    function start() {
        bindControls();
        global.OpenGecloudRefreshDiagnostics = runDiagnostics;
        runDiagnostics();
        setText("provider-status", "Official GFN handoff ready");
        setText("status-detail", "Open the official GeForce NOW website using the TV's registered browser. NVIDIA handles account sign-in, game launch and streaming.");
        byId("status-dot").style.background = "#8fc2ff";
        byId("connect-button").focus();
    }

    if (document.readyState === "loading") {
        document.addEventListener("DOMContentLoaded", start);
    } else {
        start();
    }
}(window));
