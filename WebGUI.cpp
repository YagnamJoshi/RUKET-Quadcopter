#include "WebGUI.h"

#include <WebServer.h>

#include "WebGUIConfig.h"
#include <LittleFS.h>

/*
============================================================
                    Private Variables
============================================================
*/

static WebServer server(WEBGUI_PORT);

/*
============================================================
                Private Function Prototypes
============================================================
*/

static void handleRoot();

static void handleStyle();

static void handleScript();

static void handleNotFound();

/*
============================================================
                    Route Handlers
============================================================
*/

static void handleRoot()
{
    File file = LittleFS.open("/index.html", "r");

    if (!file)
    {
        server.send(500, "text/plain", "index.html not found");
        return;
    }

    server.streamFile(file, "text/html");

    file.close();
}

static void handleStyle()
{
    File file = LittleFS.open("/style.css", "r");

    if (!file)
    {
        server.send(404, "text/plain", "style.css not found");
        return;
    }

    server.streamFile(file, "text/css");

    file.close();
}

static void handleScript()
{
    File file = LittleFS.open("/script.js", "r");

    if (!file)
    {
        server.send(404, "text/plain", "script.js not found");
        return;
    }

    server.streamFile(file, "application/javascript");

    file.close();
}

static void handleNotFound()
{
    server.send(
        404,
        "text/plain",
        "404 - Not Found");
}

/*
============================================================
                    Public Functions
============================================================
*/

bool initWebGUI()
{

    if (!LittleFS.begin(true))
{
    return false;
}
    server.on("/", HTTP_GET, handleRoot);

    server.on("/style.css", HTTP_GET, handleStyle);

    server.on("/script.js", HTTP_GET, handleScript);

    server.onNotFound(handleNotFound);

    server.begin();

    return true;
}

void updateWebGUI()
{
    server.handleClient();
}