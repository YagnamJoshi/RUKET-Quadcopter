/*
============================================================
                RUKET Ground Station
                    script.js
============================================================
*/

let socket = null;
const ESC_IDLE = 0;
const ESC_WAIT_FOR_BATTERY = 1;
const ESC_WAIT_FOR_FINISH = 2;
const ESC_COMPLETE = 3;

/*
============================================================
                    Initialization
============================================================
*/

window.onload = function ()
{
    connectWebSocket();
};

/*
============================================================
                    Navigation
============================================================
*/

function showPage(pageId)
{
    const pages = document.querySelectorAll(".page");

    pages.forEach(page =>
    {
        page.classList.add("hidden");
    });

    document.getElementById(pageId).classList.remove("hidden");

    const buttons = document.querySelectorAll(".nav-button");

    buttons.forEach(button =>
    {
        button.classList.remove("active");
    });

    event.target.classList.add("active");
}

/*
============================================================
                    WebSocket
============================================================
*/

function connectWebSocket()
{
    socket = new WebSocket("ws://" + window.location.hostname + ":81");

    socket.onopen = function ()
    {
        console.log("Connected");

        document.getElementById("connectionText").textContent = "Connected";

        document.getElementById("connectionDot")
            .classList.remove("disconnected");

        document.getElementById("connectionDot")
            .classList.add("connected");
    };

    socket.onclose = function ()
    {
        console.log("Disconnected");

        document.getElementById("connectionText").textContent = "Disconnected";

        document.getElementById("connectionDot")
            .classList.remove("connected");

        document.getElementById("connectionDot")
            .classList.add("disconnected");

        setTimeout(connectWebSocket, 2000);
    };

    socket.onerror = function (error)
    {
        console.log(error);
    };

    socket.onmessage = function (message)
    {
        try
        {
            const telemetry = JSON.parse(message.data);

            updateTelemetry(telemetry);
        }
        catch (e)
        {
            console.log("Invalid telemetry");
        }
    };
}

/*
============================================================
                Telemetry Update
============================================================
*/

function updateTelemetry(data)
{
    setText("altitude", data.altitude, " m");
    setText("temperature", data.temperature, " °C");
    setText("pressure", data.pressure, " Pa");

    setText("batteryVoltage", data.batteryVoltage, " V");
    setText("batteryPercent", data.batteryPercent, " %");

    setText("roll", data.roll, "°");
    setText("pitch", data.pitch, "°");
    setText("yaw", data.yaw, "°");

    setText("sensorAltitude", data.altitude, " m");
    setText("sensorTemperature", data.temperature, " °C");
    setText("sensorPressure", data.pressure, " Pa");

    setText("gpsSatellites", data.satellites);

    setText("latitude", data.latitude);

    setText("longitude", data.longitude);

    if (document.getElementById("gpsConnected"))
    {
        document.getElementById("gpsConnected").textContent =
            data.gpsConnected ? "Yes" : "No";
    }
    if (data.escMessage !== undefined)
{
    setText("escMessage", data.escMessage);
}
    updateArtificialHorizon(data.roll, data.pitch);
    /*
============================================================
            ESC Calibration Status
============================================================
*/

updateESCWizard(data);
}

/*
============================================================
                Artificial Horizon
============================================================
*/

function updateArtificialHorizon(roll, pitch)
{
    const sky = document.getElementById("sky");
    const ground = document.getElementById("ground");
    const line = document.getElementById("horizon-line");

    if (!sky || !ground || !line)
        return;

    const translate = pitch * 2;

    const transform =
        "translateY(" + translate + "px) rotate(" + (-roll) + "deg)";

    sky.style.transform = transform;

    ground.style.transform = transform;

    line.style.transform = transform;
}

/*
============================================================
                    Commands
============================================================
*/

function sendCommand(command, extra = {})
{
    if (socket == null)
        return;

    if (socket.readyState !== WebSocket.OPEN)
        return;

    const packet =
    {
        command: command,
        ...extra
    };

    socket.send(JSON.stringify(packet));
}

/*
============================================================
                    Buttons
============================================================
*/

document.getElementById("armButton")?.addEventListener("click", function ()
{
    sendCommand("arm");
});

document.getElementById("disarmButton")?.addEventListener("click", function ()
{
    sendCommand("disarm");
});

/*
============================================================
                Motor Test Enable
============================================================
*/

document.getElementById("motorTestEnable")
?.addEventListener("change", function ()
{
    sendCommand("motor_test_enable",
    {
        enabled: this.checked
    });

    if (!this.checked)
    {
        sliders.forEach(slider =>
        {
            slider.value = 1000;
        });

        sendCommand("motor_test",
        {
            motor: 0,
            value: 1000
        });
    }
});


/*
============================================================
                Motor Sliders
============================================================
*/

const sliders = document.querySelectorAll("input[type=range]");

sliders.forEach((slider, index) =>
{
    slider.addEventListener("input", function ()
    {
        if (!document.getElementById("motorTestEnable").checked)
        {
            return;
        }

        sendCommand("motor_test",
        {
            motor: index,
            value: Number(slider.value)
        });
    });

    slider.addEventListener("change", function ()
    {
        sendCommand("motor_test",
        {
            motor: index,
            value: 1000
        });

        slider.value = 1000;
    });
});

/*
============================================================
                PID Buttons
============================================================
*/

function applyPID()
{
    sendCommand("pid_apply");
}

function savePID()
{
    sendCommand("pid_save");
}

/*
============================================================
                ESC Wizard
============================================================
*/

function startCalibration()
{
    sendCommand("esc_calibration_start");
}

function continueCalibration()
{
    sendCommand("esc_calibration_continue");
}

function finishCalibration()
{
    sendCommand("esc_calibration_finish");
}

/*
============================================================
                Helper
============================================================
*/

function setText(id, value, suffix = "")
{
    const element = document.getElementById(id);

    if (!element)
        return;

    if (value === undefined || value === null)
        return;

    element.textContent = value + suffix;
}

/*
============================================================
                ESC Calibration Wizard
============================================================
*/

function updateESCWizard(data)
{
    if (data.escMessage !== undefined)
    {
        setText("escMessage", data.escMessage);
    }

    const start =
        document.getElementById("startCalibrationButton");

    const cont =
        document.getElementById("continueCalibrationButton");

    const finish =
        document.getElementById("finishCalibrationButton");

    if (!start || !cont || !finish)
    {
        return;
    }

    start.disabled = true;
    cont.disabled = true;
    finish.disabled = true;

    switch (data.escState)
{
    case ESC_IDLE:
            start.disabled = false;
            break;

        // Waiting for battery
        case ESC_WAIT_FOR_BATTERY:
            cont.disabled = false;
            break;

        // Waiting for finish
        case ESC_WAIT_FOR_FINISH:
            finish.disabled = false;
            break;

        // Complete
        case ESC_COMPLETE:
            start.disabled = false;
            break;
    }
}