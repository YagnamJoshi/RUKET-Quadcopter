#ifndef WEBGUI_H
#define WEBGUI_H

/*
============================================================
                    Public Functions
============================================================
*/

/**
 * @brief Initializes the Web GUI server.
 *
 * Starts the HTTP server and registers all web routes.
 *
 * @return true if initialization succeeds.
 * @return false otherwise.
 */
bool initWebGUI();

/**
 * @brief Updates the Web GUI.
 *
 * Handles incoming HTTP client requests.
 */
void updateWebGUI();

#endif