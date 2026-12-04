
module.exports = async function (context, req) {
    context.log("getReadings HTTP function started.");

    try {
        // Read the latest records returned by the Cosmos DB input binding
        const readings = context.bindings.readings || [];

        // Ensure the result is an array
        const result = Array.isArray(readings) ? readings : [];

        context.log(`Retrieved ${result.length} reading(s) from Cosmos DB.`);

        // Return the readings as JSON
        context.res = {
            status: 200,
            headers: {
                "Content-Type": "application/json",
                "Access-Control-Allow-Origin": "*",
                "Access-Control-Allow-Methods": "GET, OPTIONS",
                "Access-Control-Allow-Headers": "Content-Type"
            },
            body: {
                success: true,
                count: result.length,
                deviceId: "s19-2026512835",
                scenario: "S19",
                readings: result
            }
        };

    } catch (error) {
        context.log.error("getReadings error:", error);

        context.res = {
            status: 500,
            headers: {
                "Content-Type": "application/json",
                "Access-Control-Allow-Origin": "*"
            },
            body: {
                success: false,
                message: "Unable to retrieve readings from Cosmos DB.",
                error: error.message
            }
        };
    }
};

