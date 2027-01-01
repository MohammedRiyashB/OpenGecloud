(function (global) {
    "use strict";

    function readPlatform() {
        var hasTizen = !!(global.tizen && global.tizen.application);
        var version = "Unknown";
        if (hasTizen && global.tizen.systeminfo &&
            typeof global.tizen.systeminfo.getCapability === "function") {
            try {
                version = global.tizen.systeminfo.getCapability(
                    "http://tizen.org/feature/platform.version"
                ) || "Tizen (version unavailable)";
            } catch (error) {
                version = "Tizen (capability restricted)";
            }
        }

        return {
            isTizen: hasTizen,
            platformVersion: version,
            gamepadApi: !!(global.navigator && typeof global.navigator.getGamepads === "function"),
            online: !!(global.navigator && global.navigator.onLine),
            screen: global.screen ? global.screen.width + " × " + global.screen.height : "Unavailable",
            runtime: hasTizen ? "Samsung Tizen Web Runtime" : "Non-Tizen preview"
        };
    }

    function exitApplication() {
        if (global.tizen && global.tizen.application &&
            typeof global.tizen.application.getCurrentApplication === "function") {
            try {
                global.tizen.application.getCurrentApplication().exit();
                return true;
            } catch (error) {
                return false;
            }
        }
        return false;
    }

    global.OpenGecloudPlatform = { inspect: readPlatform, exit: exitApplication };
}(window));
