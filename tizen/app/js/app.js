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
        setText("diag-platform", info.isTizen ? "Tizen TV" : "Not Tizen");
        setText("diag-runtime", info.runtime);
        setText("diag-core", runtime ? "Loaded; GFN adapter blocked" : (global.OpenGecloudRuntimeState || "Not loaded"));
        setText("diag-gamepad", info.gamepadApi ? "Available" : "Unavailable");
        setText("diag-network", info.online ? "Online" : "Offline");
        setText("diag-display", info.screen);
    }

    function showProviderGate() {
        setText("provider-status", "GFN provider not configured");
        setText("status-detail", "No approved Tizen-compatible GeForce NOW consumer-client interface is configured. OpenGecloud will not call undocumented endpoints or imitate private session messages.");
        byId("status-dot").style.background = "#f0b85d";
    }

    function bindControls() {
        byId("connect-button").addEventListener("click", showProviderGate);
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
        showProviderGate();
        byId("connect-button").focus();
    }

    if (document.readyState === "loading") {
        document.addEventListener("DOMContentLoaded", start);
    } else {
        start();
    }
}(window));
