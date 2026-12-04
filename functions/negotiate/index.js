
module.exports = async function (context, req) {

    context.log("SignalR negotiate function started.");

    try {

        const connectionInfo = context.bindings.connectionInfo;

        if (!connectionInfo ||
            !connectionInfo.url ||
            !connectionInfo.accessToken) {

            throw new Error(
                "SignalR connection information is missing."
            );
        }

        context.res = {
            status: 200,
            headers: {
                "Content-Type": "application/json",
                "Access-Control-Allow-Origin": "*",
                "Access-Control-Allow-Methods": "GET, POST, OPTIONS",
                "Access-Control-Allow-Headers": "Content-Type"
            },
            body: {
                url: connectionInfo.url,
                accessToken: connectionInfo.accessToken
            }
        };

    } catch (error) {

        context.log.error("SignalR negotiation error:", error);

        context.res = {
            status: 500,
            headers: {
                "Content-Type": "application/json",
                "Access-Control-Allow-Origin": "*"
            },
            body: {
                success: false,
                message: error.message
            }
        };
    }
};

