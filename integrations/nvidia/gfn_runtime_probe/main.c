#include "GfnRuntimeSdk_Wrapper.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const GfnRuntimeError initResult = GfnInitializeSdk();
    if (initResult != gfnSuccess &&
        initResult != gfnInitSuccessClientOnly &&
        initResult != gfnInitSuccessCloudOnly) {
        fprintf(
            stderr,
            "GFN SDK initialization failed: %d (%s)\n",
            (int)initResult,
            GfnErrorToString(initResult)
        );
        return 1;
    }

    printf(
        "GFN Runtime SDK initialized: %d (%s)\n",
        (int)initResult,
        GfnErrorToString(initResult)
    );

    bool isCloudEnvironment = false;
    const GfnRuntimeError cloudCheckResult =
        GfnCloudCheck(NULL, NULL, &isCloudEnvironment);

    if (cloudCheckResult != gfnSuccess) {
        fprintf(
            stderr,
            "GfnCloudCheck failed: %d (%s)\n",
            (int)cloudCheckResult,
            GfnErrorToString(cloudCheckResult)
        );
        (void)GfnShutdownSdk();
        return 2;
    }

    printf(
        "Running inside a GeForce NOW game seat: %s\n",
        isCloudEnvironment ? "yes" : "no"
    );

    if (isCloudEnvironment) {
        GfnClientInfo clientInfo;
        memset(&clientInfo, 0, sizeof(clientInfo));

        const GfnRuntimeError clientInfoResult = GfnGetClientInfo(&clientInfo);
        if (clientInfoResult == gfnSuccess) {
            printf("GFN-reported client OS enum: %d\n", (int)clientInfo.osType);
            printf("GFN-reported client country: %s\n", clientInfo.country);
            printf(
                "GFN-reported average RTT: %u ms\n",
                clientInfo.RTDAverageLatencyMs
            );
        } else {
            fprintf(
                stderr,
                "GfnGetClientInfo unavailable: %d (%s)\n",
                (int)clientInfoResult,
                GfnErrorToString(clientInfoResult)
            );
        }
    } else {
        puts(
            "This process is not running inside a GFN game seat. "
            "Cloud-only session APIs were intentionally not called."
        );
    }

    (void)GfnShutdownSdk();
    return 0;
}
