(function (global) {
    "use strict";

    var GFN_URL = "https://play.geforcenow.com/";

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
            runtime: hasTizen ? "Samsung Tizen Web Runtime" : "Non-Tizen preview",
            officialGfnHandoff: !!(hasTizen && typeof global.tizen.application.launchAppControl === "function")
        };
    }

    function launchOfficialGfn(success, failure) {
        if (!global.tizen || !global.tizen.application ||
            typeof global.tizen.application.launchAppControl !== "function" ||
            typeof global.tizen.ApplicationControl !== "function") {
            if (failure) { failure("Tizen external-app launch is unavailable in this runtime."); }
            return false;
        }

        try {
            var control = new global.tizen.ApplicationControl(
                "http://tizen.org/appcontrol/operation/view",
                GFN_URL,
                "text/html"
            );
            global.tizen.application.launchAppControl(
                control,
                null,
                function () { if (success) { success(); } },
                function (error) {
                    if (failure) {
                        failure(error && error.message ? error.message : "Could not open the official GFN website.");
                    }
                }
            );
            return true;
        } catch (error) {
            if (failure) { failure(error && error.message ? error.message : "Could not request the official GFN launch."); }
            return false;
        }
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

    global.OpenGecloudPlatform = {
        inspect: readPlatform,
        launchOfficialGfn: launchOfficialGfn,
        exit: exitApplication
    };
}(window));
