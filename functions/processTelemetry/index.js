
const { randomUUID } = require("crypto");

// Calculate wet-bulb temperature using the Stull formula.
function calculateWetBulb(T, RH) {
    const value =
        T * Math.atan(0.151977 * Math.sqrt(RH + 8.313659)) +
        Math.atan(T + RH) -
        Math.atan(RH - 1.676331) +
        0.00391838 * Math.pow(RH, 1.5) *
        Math.atan(0.023101 * RH) -
        4.686035;

    return Number(value.toFixed(2));
}

// Determine wet-bulb status.
function getStatus(wetBulb) {
    if (wetBulb < 0) {
        return "FREEZING RISK";
    }

    if (wetBulb < 4) {
        return "CHILLED";
    }

    return "TOO WARM";
}

module.exports = async function (context, eventHubMessages) {

    context.log("SenseCloud telemetry processing started.");

    const docs = [];

    // Support both batch and single-message input.
    const messages = Array.isArray(eventHubMessages)
        ? eventHubMessages
        : [eventHubMessages];

    const systemProperties =
        context.bindingData.systemPropertiesArray || [];

    for (let i = 0; i < messages.length; i++) {

        try {
            let data = messages[i];

            // Parse incoming JSON.
            if (typeof data === "string") {
                data = JSON.parse(data);
            }

            if (!data || typeof data !== "object") {
                throw new Error("Invalid telemetry message.");
            }

            // Read IoT Hub system properties.
            const props = systemProperties[i] || {};

            // Prefer deviceId from the telemetry JSON.
            const deviceId =
                data.deviceId ||
                props["iothub-connection-device-id"];

            if (!deviceId) {
                throw new Error("Device ID is missing.");
            }

            // Read temperature and humidity.
            const temperature = Number(data.temperature);
            const humidity = Number(data.humidity);

            // Validate temperature.
            if (
                !Number.isFinite(temperature) ||
                temperature < -100 ||
                temperature > 100
            ) {
                throw new Error("Invalid temperature.");
            }

            // Validate humidity.
            if (
                !Number.isFinite(humidity) ||
                humidity < 0 ||
                humidity > 100
            ) {
                throw new Error("Invalid humidity.");
            }

            // Calculate wet-bulb temperature.
            const wetBulb = calculateWetBulb(
                temperature,
                humidity
            );

            // Calculate wet-bulb status.
            const status = getStatus(wetBulb);

            // Actual air temperature alert:
            // Required range is -2°C to 4°C.
            const temperatureOutOfRange =
                temperature < -2 || temperature > 4;

            // Create Cosmos DB document.
            const doc = {
                id: randomUUID(),
                deviceId: deviceId,
                scenario: data.scenario || "S19",
                temperature: temperature,
                humidity: humidity,
                wetBulb: wetBulb,
                status: status,
                temperatureOutOfRange: temperatureOutOfRange,
                receivedAt: new Date().toISOString()
            };

            docs.push(doc);

            context.log(
                `Processed ${deviceId}: ` +
                `Temperature=${temperature}°C, ` +
                `Humidity=${humidity}%, ` +
                `WetBulb=${wetBulb}°C, ` +
                `Status=${status}`
            );

        } catch (err) {
            context.log.error(
                `Message ${i} skipped:`,
                err.message
            );
        }
    }

    // Save processed readings to Cosmos DB.
    context.bindings.outputDocuments = docs;

    // Broadcast the same processed readings to SignalR.
    context.bindings.signalRMessages = docs.map(doc => ({
        target: "newReading",
        arguments: [doc]
    }));

    context.log(
        `Processed and prepared ${docs.length} reading(s) for Cosmos DB and SignalR.`
    );
};

