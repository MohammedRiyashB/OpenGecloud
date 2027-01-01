(function (global) {
    "use strict";

    global.OpenGecloudRuntimeState = "loading";

    function finish(state, module) {
        global.OpenGecloudRuntimeState = state;
        if (module) { global.OpenGecloudRuntime = module; }
        if (typeof global.OpenGecloudRefreshDiagnostics === "function") {
            global.OpenGecloudRefreshDiagnostics();
        }
    }

    var script = document.createElement("script");
    script.src = "wasm/opengecloud_wasm.js";
    script.onload = function () {
        if (typeof global.OpenGecloudWasm !== "function") {
            finish("invalid-module");
            return;
        }
        try {
            var result = global.OpenGecloudWasm();
            if (result && typeof result.then === "function") {
                result.then(function (module) { finish("ready", module); })
                    .catch(function () { finish("initialization-failed"); });
            } else {
                finish("ready", result);
            }
        } catch (error) {
            finish("initialization-failed");
        }
    };
    script.onerror = function () { finish("not-packaged"); };
    document.head.appendChild(script);
}(window));
