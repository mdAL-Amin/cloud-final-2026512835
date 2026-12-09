# SenseCloud S19 – IoT-Based Fish Market Cold Storage Monitoring System




## 1. Project Information

| Item            | Details                                                               |
| --------------- | --------------------------------------------------------------------- |
| Project Name    | SenseCloud S19 – IoT-Based Fish Market Cold Storage Monitoring System |
| Student Name    | Hossain MD Al-Amin                                                    |
| Student ID      | 2026512835                                                            |
| University      | Kyungsung University                                                  |
| Department      | Global IT                                                             |
| Scenario Number | S19                                                                   |
| Customer        | Fish Market Cold Storage                                              |
| Project Type    | Cloud Computing / Internet of Things                                  |

## 2. Project Overview

SenseCloud S19 is an IoT-based cold-storage monitoring system designed to monitor environmental conditions in a fish-market storage environment.

The system uses an ESP32-S3 microcontroller and a DHT22 sensor to collect temperature and humidity measurements. Sensor telemetry is transmitted to Microsoft Azure IoT Hub every 20 seconds.

Azure Functions processes the incoming telemetry, calculates wet-bulb temperature, classifies the storage condition, and stores sensor records in Azure Cosmos DB. Azure SignalR supports real-time communication with the SenseCloud dashboard.

The system also integrates Azure Event Grid and Azure Logic Apps to provide automated email notifications when the measured temperature falls outside the configured range of -2°C to 4°C.

## 3. System Architecture

The following diagram illustrates the main data flow and Azure service integration.

```mermaid
flowchart TD
    A["ESP32-S3 + DHT22<br/>Temperature and Humidity"] --> B["Azure IoT Hub"]
    B --> C["Azure Function<br/>processTelemetry"]
    C --> D["Wet-Bulb Calculation<br/>and Status Classification"]
    D --> E["Azure Cosmos DB<br/>Historical Readings"]
    D --> F["Azure SignalR<br/>Live Updates"]
    E --> G["getReadings API"]
    F --> H["SenseCloud Dashboard"]
    G --> H
    B --> I["Azure Event Grid"]
    I --> J["Temperature Filter<br/>Outside -2°C to 4°C"]
    J --> K["Azure Logic Apps"]
    K --> L["Email Notification"]
```



## 3.1 System Architecture

The following diagram illustrates the complete
SenseCloud S19 cloud project architecture.

![SenseCloud S19 Cloud Architecture](docs/images/architecture.png)
### Main Data Flow

1. ESP32-S3 collects temperature and humidity data using DHT22.
2. Sensor readings are transmitted to Azure IoT Hub.
3. Azure Functions processes incoming telemetry.
4. Wet-bulb temperature and storage status are calculated.
5. Sensor readings are stored in Azure Cosmos DB.
6. Azure SignalR pushes live updates to the dashboard.
7. The `getReadings` API retrieves historical sensor records.
8. Azure Event Grid filters temperature events outside the configured range.
9. Azure Logic Apps sends automated email notifications.

## 4. Technologies and Azure Services

| Technology / Service    | Purpose                                    |
| ----------------------- | ------------------------------------------ |
| ESP32-S3                | IoT microcontroller                        |
| DHT22                   | Temperature and humidity sensor            |
| Wokwi                   | Hardware simulation                        |
| Microsoft Azure IoT Hub | Receives sensor telemetry                  |
| Azure Functions         | Processes telemetry and provides APIs      |
| Azure Cosmos DB         | Stores historical sensor readings          |
| Azure SignalR Service   | Real-time dashboard communication          |
| Azure Event Grid        | Routes temperature-related events          |
| Azure Logic Apps        | Automates email notifications              |
| HTML, CSS, JavaScript   | Dashboard development                      |
| Electron                | Desktop dashboard application, if included |

## 5. Azure Resource Inventory

Complete the tier, region, and tags using your actual Azure Portal resource details.

| Resource Name                 | Resource Type         | Tier / Plan             | Region                | Tags   |
| ----------------------------- | --------------------- | ----------------------- | --------------------- | ------ |
| `overbot-iot-hub`             | Azure IoT Hub         | Verify in Portal        | Verify                | Verify |
| Your Function App name        | Azure Function App    | Verify                  | Verify                | Verify |
| `iotdb`                       | Cosmos DB Database    | Database configuration  | Verify account region | Verify |
| `telemetry`                   | Cosmos DB Container   | Container configuration | Same as account       | Verify |
| `sensecloud-signalra`         | Azure SignalR Service | Verify                  | Verify                | Verify |
| Your Event Grid resource name | Event Grid            | Verify                  | Verify                | Verify |
| Your Logic App name           | Logic App             | Verify                  | Verify                | Verify |
| Your Storage Account name     | Azure Storage Account | Verify                  | Verify                | Verify |

*Note: The names and configurations marked for verification must be replaced with the actual values from your Azure subscription.*

## 6. Derived Metric and Status Calculation

### 6.1 Wet-Bulb Temperature

The project calculates wet-bulb temperature from the measured air temperature and relative humidity using the Stull approximation.

The formula is:

```text
Tw = T * atan(0.151977 * sqrt(RH + 8.313659))
   + atan(T + RH)
   - atan(RH - 1.676331)
   + 0.00391838 * RH^(3/2) * atan(0.023101 * RH)
   - 4.686035
```

Where:

- `Tw` = Wet-bulb temperature (°C)
- `T` = Air temperature (°C)
- `RH` = Relative humidity (%)
- `atan` = Inverse tangent function

### 6.2 Storage Status Classification

The calculated wet-bulb temperature is used to determine the monitoring status.

| Wet-Bulb Temperature | Status        | Description                  |
| -------------------- | ------------- | ---------------------------- |
| Below 0°C            | FREEZING RISK | Potential freezing condition |
| 0°C to below 4°C     | CHILLED       | Chilled condition            |
| 4°C or above         | TOO WARM      | Requires attention           |

### 6.3 Test Vector Results

The following two test vectors are included in the project calculation examples.

| Test   | Air Temperature | Relative Humidity | Wet-Bulb Result | Status   |
| ------ | --------------: | ----------------: | --------------: | -------- |
| Test 1 |             3°C |               90% |          2.02°C | CHILLED  |
| Test 2 |             8°C |               85% |          6.47°C | TOO WARM |
| Test 1 |            -3°C |               90% |          2.02°C | FRIZING RISK |


These are calculation test examples, not claims of measured field performance.

## 7. Automated Temperature Alert

The project uses Azure Event Grid and Azure Logic Apps for automated email notifications.

The Event Grid advanced filter checks the following telemetry field:

```text
data.body.temperature
```

The configured `NumberNotInRange` condition identifies normal sensor temperature readings outside the range of -2°C to 4°C.

When a matching event is routed to Logic Apps, the workflow processes the sensor information and sends an email notification.

The email can contain:

- Device ID
- Temperature
- Humidity
- Message count
- Event timestamp

**Important:** This normal-temperature email alert is separate from the dashboard's wet-bulb status classification.

## 8. Project Extension

### Wet-Bulb-Based Storage Condition Monitoring and Device Activity Monitoring

The project includes additional monitoring features beyond basic temperature and humidity display.

**Wet-bulb-based classification:** The system calculates wet-bulb temperature and identifies three conditions: FREEZING RISK, CHILLED, and TOO WARM. This makes environmental information easier to interpret on the dashboard.

**Device activity monitoring:** The dashboard tracks the time since the last sensor reading. It can highlight stale readings, and the project configuration includes a five-minute silent-device detection threshold.

These features were selected to make the monitoring interface more informative and help users identify environmental or communication problems.

*Confirm that these are the extension features you are submitting, and adjust this section if your instructor expects a different extension.*

# 8.0 Azure IoT Hub Setup and Device Registration

This section presents the Azure IoT Hub configuration and IoT device registration for the SenseCloud S19 project.

The Azure Portal screenshots provide evidence of the IoT Hub resource, registered device identity, and device authentication configuration.
### Azure IoT Hub Device Registration

![Azure IoT Hub Configuration](docs/evidence/1.0%20iot-hub/IoT-hub.png)

# 8.0.1 Registered IoT Device

The device identity st19-2026512835 is registered in the Azure IoT Hub. The device is configured as an IoT device and uses Shared Access Signature (SAS) authentication.
### 1.2 Device Registration

![Registered IoT Device](docs/evidence/1.0%20iot-hub/Device-st19-2026512835.png)

# 8.0.2 Azure IoT Hub Overview

The Azure IoT Hub Overview page displays the resource status, deployment region, pricing tier, registered device count, and message usage information.

### 1.3 Device Primary Key

![IoT Device Key](docs/evidence/1.0%20iot-hub/Device%20Key.png)

## Result: Telemetry Data Arriving in Azure
This screenshot provides evidence of sensor telemetry data arriving at the Microsoft Azure IoT Hub from the registered IoT device.

![Data Arrives in Azure IoT Hub](docs/images/1.0%20iot%20hub%20result/data%20arrives%20in%20Azure.png)

## 1.1 Azure Storage Account Setup

Azure Storage Account is included in the SenseCloud S19 project infrastructure to provide cloud-based storage capabilities.

The Azure Storage Center displays the Storage Accounts available under the Azure for Students subscription. The storage account selected for this project is `st192026512835`.

### 1.1.1 Storage Account Configuration

The selected Storage Account has the following configuration:

| Property | Configuration |
|---|---|
| Storage Account Name | `st192026512835` |
| Resource Type | Storage Account |
| Account Kind | StorageV2 |
| Resource Group | `overobot` |
| Location | Korea Central |
| Subscription | Azure for Students |

**Screenshot: Azure Storage Account Overview**

![Azure Storage Account](docs/evidence/1.1%20storage/Storage%20account.png)

### 1.1.2 Blob Storage Container Configuration

The Azure Storage Account contains six Blob Storage containers. These containers are configured to organize storage data and support the project's cloud infrastructure.

The following containers are visible in the Azure Portal:

| No. | Container Name | Access Level |
|---|---|---|
| 1 | `$logs` | Private |
| 2 | `azure-webjobs-eventhub` | Private |
| 3 | `azure-webjobs-hosts` | Private |
| 4 | `azure-webjobs-secrets` | Private |
| 5 | `processed` | Private |
| 6 | `raw-telemetry` | Private |

The `raw-telemetry` and `processed` containers are intended to organize raw and processed sensor data, respectively. The other containers are associated with Azure platform and application infrastructure.

All six containers are configured with private access, preventing anonymous public access.

**Screenshot: Azure Blob Storage Containers**

![Azure Blob Storage Containers](docs/evidence/1.1%20storage/Containers.png)


### 1.1.3 Azure IoT Hub Message Routing Configuration

The Azure IoT Hub (`overobot-iot`) contains four message routing rules. These routes are configured to direct incoming device telemetry messages to different endpoints and support the project's cloud data processing and event management infrastructure.

The following message routes are visible in the Azure Portal:

| No. | Route Name | Data Source | Routing Query | Endpoint |
| --- | --- | --- | --- | --- |
| 1 | `to-events` | DeviceMessages | `true` | events |
| 2 | `to-archive` | DeviceMessages | `true` | archive-storage |
| 3 | `to-functions` | DeviceMessages | `true` | events |
| 4 | `RouteToEventGrid` | DeviceMessages | `true` | eventgrid |

All four routes use `DeviceMessages` as their data source and the routing query `true`, meaning that all incoming device messages match these routing rules.

The `to-events` and `to-functions` routes direct messages to the built-in Events endpoint, supporting event processing and Azure Functions integration. The `to-archive` route directs messages to the `archive-storage` endpoint for data archiving, while `RouteToEventGrid` forwards messages to the Event Grid endpoint for event-driven integration.

These message routing configurations help organize incoming IoT telemetry and support data processing, event handling, and storage operations within the cloud infrastructure.

**Screenshot: Azure IoT Hub Message Routing Configuration**

![Azure IoT Hub Message Routing Configuration](docs/evidence/1.1%20storage/Containers.png)

### Wokwi Simulation and Telemetry Verification

The ESP32-S3 and DHT22 simulation in Wokwi was used to verify that telemetry is generated and transmitted to Azure IoT Hub. In this test, the DHT22 temperature slider was changed to **-6.2°C** with a humidity of **86.5%** to simulate a low-temperature condition in the cold storage.

The serial monitor confirms the following startup sequence:

1. The DHT22 sensor was initialized.
2. The ESP32-S3 connected to the `Wokwi-GUEST` Wi-Fi network and received the IP address `10.10.0.2`.
3. The device time was synchronized and the MQTT configuration was completed.
4. The device connected to Azure IoT Hub at `overobot-iot.azure-devices.net`.

After the connection was established, the device sent telemetry messages in JSON format containing `deviceId`, `scenario`, `temperature`, `humidity`, `msgCount` and `timestamp`. The first message reported 23.50°C, and the second and third messages reported -6.20°C after the sensor value was changed. The timestamps show that messages were sent at 20-second intervals.

| Message Count | Device ID | Scenario | Temperature (°C) | Humidity (%) | Timestamp |
|---|---|---|---|---|---|
| 1 | st19-2026512835 | S19 | 23.50 | 86.50 | 1796535725 |
| 2 | st19-2026512835 | S19 | -6.20 | 86.50 | 1796535745 |
| 3 | st19-2026512835 | S19 | -6.20 | 86.50 | 1796535765 |

Since -6.2°C is below 0°C, this reading falls into the **FREEZING RISK** category of the dashboard status logic.

![Wokwi serial monitor showing telemetry messages sent to Azure IoT Hub](docs/images/1.1%20storage%20result/verify%20monitor.png)

*Figure: Wokwi simulation with the DHT22 set to -6.2°C and the serial monitor showing successful telemetry transmission to Azure IoT Hub.*

### Archived Telemetry File Verification

To verify that telemetry reaches Azure and is archived, an archived message file (`43.json`) was downloaded and opened in Visual Studio Code. The file contains the message envelope added by Azure IoT Hub together with the original telemetry payload sent by the ESP32-S3 device.

The envelope shows that the message was enqueued at `2026-12-06T05:43:22.4720000Z` and that it originated from the device `st19-2026512835`, authenticated with a device-scoped SAS token issued by IoT Hub. The content type is `application/json` with `utf-8` encoding.

The message body matches the third message shown in the Wokwi serial monitor:

| Field | Value |
|---|---|
| deviceId | st19-2026512835 |
| scenario | S19 |
| temperature | -6.20 |
| humidity | 86.50 |
| msgCount | 3 |
| timestamp | 1796535765 |

This confirms that the telemetry sent from the simulated device (temperature -6.20°C, humidity 86.50%, message count 3) was received by Azure IoT Hub unchanged.

![Archived telemetry JSON file opened in VS Code](docs/images/1.1%20storage%20result/verify%20json.png)

*Figure: Contents of `43.json`, showing the IoT Hub message envelope and the telemetry body with temperature -6.20 and msgCount 3.*

### 1.2 Create an Azure Cosmos DB Account

Blob Storage keeps each telemetry message as a separate file, which is suitable for archiving but difficult to search. Azure Cosmos DB stores each sensor reading as a JSON document that can be queried, and the dashboard later reads its reading history from this database.

To create the database account, **Azure Cosmos DB** was searched for in the Azure Portal and the **+ Create** option was used. The resulting Cosmos DB account is listed in the Azure Cosmos DB service page with the following details:

| Property | Value |
|---|---|
| Account Name | `overobott-cosmos-db` |
| Status | Online |
| Subscription | Azure for Students |
| Write Region | Korea Central |
| Read Region | Korea Central |

The account status is **Online**, which confirms that it was deployed successfully and is ready to store telemetry documents.

![Azure Cosmos DB account overobott-cosmos-db in the Azure Portal](docs/evidence/2%20function%20%26%20cosmos%20db/Azure%20Cosmos%20DB.png)

*Figure: Azure Cosmos DB account list showing `overobott-cosmos-db` with status Online in Korea Central.*

### 1.2.1 Cosmos DB Access Keys

The Azure Functions authenticate to the Cosmos DB account `overobott-cosmos-db` using the account endpoint and access keys, which are available in the **Keys** section of the Azure Portal under **Settings**. The **Read-write Keys** tab lists the account URI (`https://overobott-cosmos-db.documents.azure.com:443/`), the primary and secondary keys, and the primary and secondary connection strings.

The screenshot below shows this page. **Security note:** the keys visible in this screenshot were regenerated immediately after the screenshot was taken and are no longer valid. The current keys are stored only in the Function App configuration and the local `local.settings.json` file, which is excluded from the repository.

![Azure Cosmos DB Keys page for overobott-cosmos-db](docs/evidence/2%20function%20%26%20cosmos%20db/cosmos%20DB%20keys.png)

*Figure: Keys page of the Cosmos DB account `overobott-cosmos-db`. The displayed keys have been regenerated and are no longer active.*
### 1.2.3 Azure Function App

An Azure Function App was created to host the serverless functions that process the incoming IoT telemetry. The Function App for this project is **`st19-2026512835`**, which appears in the Function App list of the Azure Portal with the following details:

| Property | Value |
|---|---|
| Function App Name | `st19-2026512835` |
| Status | Running |
| Location | Korea Central |
| Pricing Tier | Dynamic (Consumption) |
| App Service Plan | `ASP-overobot-bdb6` |
| Subscription | Azure for Students |
| App Type | Function App |

The status **Running** confirms that the Function App was deployed successfully and is active.

![Azure Function App list showing st19-2026512835 running in Korea Central](docs/evidence/2%20function%20%26%20cosmos%20db/function%20app.png)

*Figure: Function App list in the Azure Portal. The project Function App `st19-2026512835` is Running in Korea Central.*
### 1.2.4 Function App Environment Variables

The Function App `st19-2026512835` reads its connection settings from **Environment variables** (App settings) in the Azure Portal, instead of storing them in the source code. This keeps credentials out of the GitHub repository.

The following application settings were configured for the telemetry pipeline:

| Setting Name | Purpose |
|---|---|
| `IoTHubConnection` | Connection setting used by the function to read telemetry from Azure IoT Hub |
| `IoTHubEventHubName` | Name of the IoT Hub Event Hub-compatible endpoint that the function listens to |
| `CosmosDbConnection` | Connection setting used by the function to write readings to Azure Cosmos DB |

The page also lists other settings, including `AzureWebJobsStorage`, `AzureSignalRConnectionString`, `APPLICATIONINSIGHTS_CONNECTION_STRING`, `FUNCTIONS_EXTENSION_VERSION`, `FUNCTIONS_WORKER_RUNTIME` and `WEBSITE_NODE_DEFAULT_VERSION`.

**Security note:** All setting values are hidden in this screenshot (the **Show value** option was not used), so no keys or connection strings are published.

![Environment variables of the Function App st19-2026512835](docs/evidence/2%20function%20%26%20cosmos%20db/Environment%20variables.png)

*Figure: App settings of the Function App `st19-2026512835`. The settings `CosmosDbConnection`, `IoTHubConnection` and `IoTHubEventHubName` are highlighted. All values are hidden.*

### 1.2.5 CosmosDbConnection Application Setting

The Function App reads its Cosmos DB connection from the application setting **`CosmosDbConnection`**. The setting was added in the Function App's **Environment variables** page using **Add/Edit application setting**. Its value is a connection string made of the account endpoint of `overobott-cosmos-db` (`https://overobott-cosmos-db.documents.azure.com:443/`) and an account key. The **Deployment slot setting** option is not enabled.

Storing the connection string as an application setting keeps the access key out of the source code and out of this repository.

**Security note:** The connection string value is hidden in the screenshot below, and the Cosmos DB keys were regenerated after the documentation screenshots were taken.

![CosmosDbConnection application setting in the Function App](docs/evidence/2%20function%20%26%20cosmos%20db/CosmosDbConnection.png)

*Figure: The `CosmosDbConnection` application setting of the Function App `st19-2026512835`. The value is masked.*

### Cosmos DB Database and Container

Telemetry readings are stored in the Cosmos DB account `overobott-cosmos-db`. The Data Explorer shows the database **`iotdb`** and the container **`telemetry`**, which holds one JSON document for each sensor reading. The container also provides the standard **Items**, **Stored Procedures**, **User Defined Functions** and **Triggers** nodes.

The **Scale** settings of the `telemetry` container are configured as follows:

| Setting | Value |
|---|---|
| Database | `iotdb` |
| Container | `telemetry` |
| Throughput mode | Autoscale |
| Maximum throughput | 1000 RU/s |
| Minimum throughput | 100 RU/s (10% of the maximum) |
| Storage capacity | Unlimited |

With autoscale, the container throughput scales between 100 RU/s and 1000 RU/s depending on usage. The portal's cost estimate for this setting ranges from $8.76 to $87.60 per month. The portal also notes that the free tier covers the first 1000 RU/s and 25 GB of storage, so the total RU/s across the account must stay at or below 1000 to keep the account free.

**Screenshot: Azure Cosmos DB Connection Verification**

### Screenshot: Azure Cosmos DB Connection Verification

![Azure Cosmos DB Connection](docs/evidence/2%20function%20%26%20cosmos%20db/CosmosDbConnection.png)

*Figure: Data Explorer of `overobott-cosmos-db` showing the `telemetry` container in the `iotdb` database, with autoscale throughput of 100 to 1000 RU/s.*

### 1.2.6 Azure Functions in the Function App

The Function App `st19-2026512835` (resource group `overobot`, Korea Central, status Running) hosts the three functions of the project, shown in the **Functions** tab:

| Function | Role in the project |
|---|---|
| `processTelemetry` | Processes incoming telemetry from Azure IoT Hub |
| `getReadings` | Provides sensor readings through the data API |
| `negotiate` | Provides the connection information for Azure SignalR |

New functions are created with **Create function**, which opens the **Select a template** step. The templates relevant to this project are:

- **IoT Hub (Event Hub)**: runs a function whenever the IoT Hub receives a new event
- **Azure Event Hub trigger**: runs a function whenever an event hub receives a new event
- **HTTP trigger**: runs a function whenever it receives an HTTP request

![Functions tab of the Function App st19-2026512835 with the Create function template list](docs/evidence/2%20function%20%26%20cosmos%20db/functions.png)

*Figure: The Function App `st19-2026512835` lists `processTelemetry`, `getReadings` and `negotiate`. The Create function panel shows the available trigger templates.*

### 1.2.7 IoTHubConnection Application Setting

The Function App reads its IoT Hub connection from the application setting **`IoTHubConnection`**, added in the **Environment variables** page of `st19-2026512835` using **Add/Edit application setting**. Its value is the Event Hub-compatible endpoint of the IoT Hub `overobot-iot` together with a shared access policy and key. The **Deployment slot setting** option is not enabled.

Storing the connection as an application setting keeps the access key out of the source code and out of this repository.

**Security note:** The value is truncated and masked in the screenshot below, so the shared access key is not published.

![IoTHubConnection application setting in the Function App](docs/evidence/2%20function%20%26%20cosmos%20db/IoTHubConnection.png)

*Figure: The `IoTHubConnection` application setting of the Function App `st19-2026512835`. The key part of the value is hidden.*

### 1.2.8 IoTHubEventHubName Application Setting

The Function App reads the name of the IoT Hub's Event Hub-compatible endpoint from the application setting **`IoTHubEventHubName`**, added in the **Environment variables** page of `st19-2026512835`. The **Deployment slot setting** option is not enabled.

**Security note:** Any key values are hidden in the screenshot below, so no credentials are published.

![IoTHubEventHubName application setting in the Function App](docs/evidence/2%20function%20%26%20cosmos%20db/IoTHubEventHubName.png)

*Figure: The `IoTHubEventHubName` application setting of the Function App `st19-2026512835`.*

### 1.2.9 Azure Function App and Registered Functions

The serverless backend of SenseCloud S19 is hosted in an Azure Function App named `st19-2026512835`. As shown in the Overview page below, the Function App is in the **Running** state, is deployed in the **Korea Central** region under the `overobot` resource group, and uses the **Azure for Students** subscription.

The **Functions** tab lists the three functions registered in this Function App:

| Function | Purpose in the project |
|---|---|
| `processTelemetry` | Processes incoming sensor telemetry |
| `getReadings` | Provides sensor readings for the dashboard (Sensor Data API) |
| `negotiate` | Provides the connection details required by Azure SignalR |

The **Create function** panel in the same screenshot shows the available trigger templates in the Azure Portal. The highlighted templates are the **HTTP trigger**, which runs a function when it receives an HTTP request, and the **Azure Event Hub trigger** and **IoT Hub (Event Hub)** templates, which run a function whenever new telemetry events arrive from Azure IoT Hub.

![Azure Function App showing processTelemetry, getReadings and negotiate functions](docs/evidence/2%20function%20%26%20cosmos%20db/functions.png)

*Figure: Function App `st19-2026512835` with the three registered functions and the trigger template selection.*

### 1.2.10 processTelemetry Function Bindings (function.json)

The `processTelemetry` function is configured through its `function.json` file, which defines one input trigger and two output bindings, as shown in the **Code + Test** view of the Azure Portal.

| Binding | Type | Direction | Key settings |
|---|---|---|---|
| `eventHubMessages` | `eventHubTrigger` | in | Event hub name `%IoTHubEventHubName%`, connection `IoTHubConnection`, consumer group `functions`, cardinality `many`, data type `string` |
| `outputDocuments` | `cosmosDB` | out | Database `iotdb`, container `telemetry`, connection `CosmosDbConnection`, partition key `/deviceId`, `createIfNotExists: false` |
| `signalRMessages` | `signalR` | out | Hub name `sensors`, connection setting `AzureSignalRConnectionString` |

The function is triggered by telemetry events received from Azure IoT Hub through its Event Hub-compatible endpoint. Processed readings are written to the `telemetry` container of the `iotdb` Cosmos DB database and are also sent to the `sensors` Azure SignalR hub for real-time dashboard updates. Connection details are referenced by application setting names only, so no credentials are stored in the code or in this repository.

![processTelemetry function.json bindings](docs/evidence/2%20function%20%26%20cosmos%20db/processTelemetry%20%20function.json%20Code.png)

*Figure: `function.json` of `processTelemetry` showing the Event Hub trigger, Cosmos DB output and SignalR output bindings.*

---

### 1.2.11 processTelemetry Function Code (index.js)

The processing logic of the function is implemented in `index.js`. The visible part of the code contains two helper functions and the start of the main handler.

**Wet-bulb temperature calculation.** The function `calculateWetBulb(T, RH)` computes the wet-bulb temperature from the air temperature (`T`) and relative humidity (`RH`) using the Stull approximation. The result is rounded to two decimal places.

**Status classification.** The function `getStatus(wetBulb)` assigns a status to the calculated wet-bulb temperature:

| Wet-bulb temperature | Status |
|---|---|
| Below 0 °C | `FREEZING RISK` |
| 0 °C to below 4 °C | `CHILLED` |
| 4 °C or above | `TOO WARM` |

**Main handler.** The exported asynchronous function receives `context` and `eventHubMessages`, logs the message `SenseCloud telemetry processing started.`, and accepts both batched and single-message input by converting the input into an array before processing.

![processTelemetry index.js code](docs/evidence/2%20function%20%26%20cosmos%20db/processTelemetry%20%20index.js%20Code.png)

*Figure: `index.js` of `processTelemetry` showing the Stull wet-bulb calculation, status logic and handler start.*
### 1.2.12 Function App Log Stream

The **Log stream** page of the Function App `st19-2026512835` was used to monitor the runtime activity of the Azure Functions host. The log was captured with **App Insights Logs** selected as the source.

The visible log entries show the following:

- **Event Hub listener active:** the Functions host is receiving events from the IoT Hub-compatible Event Hub `iothub-ehub-overobot-i-58124853-130d6803ef` using the consumer group `functions`. The listener processes two partitions (`0` and `1`), and each receive cycle completes successfully.
- **Idle polling:** in the captured interval, the receive cycles report `Event Count: 0`, which means no new telemetry messages arrived during that moment and the host was waiting for new events.
- **Storage connectivity:** the host renews its lease in the `azure-webjobs-hosts` blob container of the Storage Account `st192026512835`, and the requests return `200 OK`.
- **Credentials protected:** the `Authorization` header is displayed as `REDACTED` by the platform, so no secrets are exposed.

This confirms that the `processTelemetry` function is deployed with a running Event Hub listener that is ready to process incoming IoT Hub telemetry.

![Function App log stream showing the Event Hub listener running](docs/images/2.function%20%26%20cosmos%20db%20result/log%20stream.png)

*Figure: Log stream of `st19-2026512835` showing the Event Hub listener on partitions 0 and 1 and successful storage lease renewals.*

### 1.2.13 Telemetry Documents Stored in Cosmos DB

The processed telemetry is stored in the Azure Cosmos DB account `overobott-cosmos-db`. The **Data Explorer** was used to inspect the `telemetry` container of the `iotdb` database with the following query, which returns the newest documents first:

```sql
SELECT * FROM c ORDER BY c._ts DESC
```

The query returned documents (the first 100 are displayed), which confirms that sensor readings are being written to the database. The most recent document contains the following fields:

| Field | Value shown | Description |
|---|---|---|
| `deviceId` | `st19-2026512835` | IoT Hub device that sent the reading (also the partition key) |
| `scenario` | `S19` | Project scenario identifier |
| `temperature` | `-6.2` | Measured temperature (°C) |
| `humidity` | `86.5` | Measured relative humidity (%) |
| `wetBulb` | `-7.25` | Derived wet-bulb temperature (Stull approximation) |
| `status` | `FREEZING RISK` | Status derived from the wet-bulb temperature |
| `temperatureOutOfRange` | `true` | Flag indicating the reading is outside the expected range |
| `receivedAt` | `2026-12-06T05:43:23.571Z` | Time the reading was received |

Each document also contains the automatically generated Cosmos DB system properties (`_rid`, `_self`, `_etag`, `_attachments` and `_ts`).

This document shows a derived metric (`wetBulb`) and a status (`status`) calculated by the `processTelemetry` function, so the results of the cloud processing are visible in the database, not only the raw sensor values.

![Cosmos DB Data Explorer showing telemetry documents in the iotdb database](docs/images/2.function%20%26%20cosmos%20db%20result/data%20in%20Cosmos%20DB.png)

*Figure: Data Explorer of `overobott-cosmos-db` showing documents in the `telemetry` container, including `wetBulb` and `status`.*

## 3. Build a Sensor Data API

The Sensor Data API is implemented by the HTTP-triggered Azure Function `getReadings` in the Function App `st19-2026512835`. It returns the most recent telemetry readings stored in Cosmos DB as JSON, so that the dashboard can load data through a simple web request.

### 3.1 getReadings Function Bindings (function.json)

| Binding | Type | Direction | Key settings |
|---|---|---|---|
| `req` | `httpTrigger` | in | Auth level `function`, method `get`, route `getReadings` |
| `res` | `http` | out | HTTP response |
| `readings` | `cosmosDB` | in | Database `iotdb`, container `telemetry`, connection `CosmosDbConnection`, query `SELECT TOP 20 * FROM c ORDER BY c._ts DESC` |

The function accepts only HTTP `GET` requests and requires a function key (`authLevel: function`). The Cosmos DB input binding retrieves the 20 newest documents from the `telemetry` container, ordered by the `_ts` timestamp in descending order. The connection is referenced by an application setting name only, so no credentials are stored in the code.

![getReadings function.json bindings](docs/evidence/3.Build%20a%20Sensor%20Data%20API/Function%20%20getReadings%20function.json.png)

*Figure: `function.json` of `getReadings` showing the HTTP trigger, HTTP output and Cosmos DB input bindings.*

### 3.2 getReadings Function Code (index.js)

The handler in `index.js` performs the following steps:

1. Logs that the HTTP function has started.
2. Reads the latest records provided by the Cosmos DB input binding (`context.bindings.readings`) and ensures the result is an array.
3. Logs the number of readings retrieved from Cosmos DB.
4. Returns an HTTP `200` response with a JSON body containing `success`, `count`, `deviceId`, `scenario` and `readings`.
5. Sets the response headers `Content-Type: application/json` and CORS headers (`Access-Control-Allow-Origin: *`, `Access-Control-Allow-Methods: GET, OPTIONS`, `Access-Control-Allow-Headers: Content-Type`) so that the browser-based dashboard can call the API.
6. If an error occurs, the `catch` block logs the error and returns an HTTP `500` response.

The **Get Function URL** panel in the Azure Portal provides the endpoint of the function under the Function App's `azurewebsites.net` domain. The endpoint is protected by a function key, which is not published in this repository.

![getReadings index.js code and Get Function URL panel](docs/evidence/3.Build%20a%20Sensor%20Data%20API/Function%20%20getReadings%20index.js.png)

*Figure: `index.js` of `getReadings` showing the JSON response and CORS headers.*
### 3.3 API Test and HTTP Response

The `getReadings` API was tested with the **Test/Run** feature in the **Code + Test** view of the Azure Portal. The test returned **HTTP 200 OK**, which confirms that the function runs successfully and can be called with function-level authentication.

The JSON response contains the following top-level fields:

| Field | Value shown | Description |
|---|---|---|
| `success` | `true` | The request was processed without error |
| `count` | `20` | Number of readings returned (matches `SELECT TOP 20`) |
| `deviceId` | `s19-2026512835` | Device identifier included in the response |
| `scenario` | `S19` | Project scenario identifier |
| `readings` | array | The 20 most recent telemetry documents from Cosmos DB |

The newest reading in the response contains `temperature` -6.2, `humidity` 86.5, the derived `wetBulb` value -7.25 and the status `FREEZING RISK`, which matches the document shown in Cosmos DB Data Explorer (section 1.2.13).

The function log confirms the successful execution: it records that the HTTP function started, that **20 readings were retrieved from Cosmos DB**, and that `Functions.getReadings` completed with status *Succeeded* in about 10 ms.

![getReadings Test/Run showing HTTP 200 OK and JSON response](docs/images/3.Build%20a%20Sensor%20Data%20API%20result/HTTP%20response.png)

*Figure: Test/Run output of `getReadings` showing HTTP 200 OK, `count: 20` and the sensor readings in JSON.*

### 3.4 Calling the API from a Web Browser

The `getReadings` endpoint was also called directly from a web browser using an HTTP `GET` request to the route `/api/getReadings` of the Function App `st19-2026512835`. The request is authorized with a function key, which is passed as the `code` query parameter. The key is **not published** in this repository and has been removed from the screenshot.

The browser displays the same JSON structure as the Test/Run output: `success: true`, `count: 20`, the scenario `S19` and a `readings` array with the 20 newest telemetry documents. The latest reading contains the derived `wetBulb` value (-7.25) and the status `FREEZING RISK`. Earlier documents in the list contain other temperature values (for example 23.5 °C), which shows that the API returns the stored history of readings.

This confirms that the Sensor Data API can be accessed over HTTPS by a browser-based client such as the dashboard.

![getReadings API response in the browser](docs/images/3.Build%20a%20Sensor%20Data%20API%20result/function%20URL%20api%20in%20browser.png)

*Figure: JSON response of the `getReadings` API opened in a browser (function key hidden).*

## 4. Build a Live Sensor Dashboard

The SenseCloud S19 dashboard is a browser-based interface written in HTML, CSS and JavaScript. It is developed in Visual Studio Code and also packaged as a desktop application with Electron.

### 4.1 Dashboard Project and Preparation

**Step 1: Copy the function URL.** The dashboard reads sensor data from the `getReadings` API (see Section 3). In the Azure Portal, open the Function App `st19-2026512835`, select the function `getReadings`, open **Code + Test**, and click **Get function URL**. Then copy the **default (Function key)** URL with the copy icon. If the function key is renewed, the old URL stops working, so the URL must be copied again.

> **Security note:** the function URL contains a secret function key (`?code=...`). It is used only locally in the dashboard code and is **not published** in this repository. In the public files, it must be replaced by a placeholder such as `<FUNCTION_URL_WITH_KEY>`.

**Step 2: Open the dashboard project.** The dashboard project is the folder `sensecloud-dashboard`, which contains the following files:

| File | Description |
|---|---|
| `dashboard.html` | Main dashboard page (HTML, CSS and JavaScript) |
| `dashboard2.html` | Second version of the dashboard page |
| `main.js` | Electron main script |
| `package.json` / `package-lock.json` | Node.js project configuration and dependency lock file |
| `node_modules/` | Installed dependencies (not uploaded to GitHub) |

**Dashboard page 1 (`dashboard.html`).** This page has the title **SenseCloud Live Dashboard**. It loads the **Microsoft SignalR JavaScript client (version 8.0.7)** from the Cloudflare CDN, which is used for the real-time updates described in Section 5. The `<style>` block defines a set of CSS colour variables (background, navy, blue, cyan, text, muted, border, green and red) and the layout styles for the page container, header and brand area.

![SenseCloud dashboard project in Visual Studio Code (dashboard.html)](docs/evidence/4.%20Build%20a%20Live%20Sensor%20Dashboard/dashboard%20page.png)

*Figure 4.1a: The `sensecloud-dashboard` project in Visual Studio Code with `dashboard.html` open.*

**Dashboard page 2 (`dashboard2.html`).** This second version uses a lighter visual style. Its CSS defines:

- a page layout with a heading (`h1`) and a `.subtitle`;
- a `#status` message area with two variants: `#status.error` (red text on a light red background) and `#status.warning` (amber text on a light yellow background);
- a responsive `.cards` grid (`repeat(auto-fit, minmax(190px, 1fr))`) for the measurement cards;
- shared `.card` and `.chart-box` styles (white background, rounded corners, padding and a light shadow) and a `.label` style.

The `<script>` block of this page contains a JavaScript function named `loadReadings`, which is the function that loads the readings for display.

![dashboard2.html in Visual Studio Code](docs/evidence/4.%20Build%20a%20Live%20Sensor%20Dashboard/dashboard%20page%202.png)

*Figure 4.1b: `dashboard2.html` open in Visual Studio Code, showing the status, card and chart-box styles and the `loadReadings` function in the script block.*

### 4.2 Electron Main Process (main.js)

The dashboard is packaged as a desktop application with **Electron**. The file `main.js` is the entry point of the application and performs the following tasks:

- Imports `app` and `BrowserWindow` from the `electron` module and the Node.js `path` module.
- Creates an application window of **1200 × 800 pixels** with a minimum size of **800 × 600 pixels**.
- Uses secure web preferences: `nodeIntegration` is set to `false` and `contextIsolation` is set to `true`, so the dashboard page cannot access Node.js APIs directly.
- Loads the dashboard pages `dashboard.html` and `dashboard2.html` from the project folder with `win.loadFile()`.
- Creates the window when the application is ready, re-creates it when the application is activated and no window is open (macOS behaviour), and quits the application when all windows are closed (except on macOS).

The line that opens the Developer Tools is present as a comment and can be enabled for debugging.

![Electron main.js of the SenseCloud dashboard](docs/evidence/4.%20Build%20a%20Live%20Sensor%20Dashboard/main.js.png)

*Figure 4.2: `main.js` of the Electron dashboard application.*

### 4.3 Project Configuration (package.json)

The file `package.json` describes the Node.js project of the dashboard:

| Property | Value |
|---|---|
| `description` | SenseCloud S19 IoT Cold Storage Dashboard |
| `main` | `main.js` |
| `scripts.start` | `electron .` |
| `devDependencies` | `electron` `^45.6.1` |
| `license` | `ISC` |
| `type` | `commonjs` |

The dashboard is started from the project folder with the command `npm start`, which runs `electron .` and opens the application window defined in `main.js`. The `dependencies` section lists the supporting packages installed with the project (`debug`, `env-paths`, `graceful-fs`, `ms`, `progress`, `semver`, `sumchecker`, `undici` and `undici-types`).

![package.json of the SenseCloud dashboard](docs/evidence/4.%20Build%20a%20Live%20Sensor%20Dashboard/package.json.png)

*Figure 4.3: `package.json` of the Electron dashboard project.*

### 4.4 Electron Project Initialisation

The dashboard project was initialised in the folder `sensecloud-dashboard` with the command `npm init -y`, which generated the file `package.json`. The terminal output shows the project name `sensecloud-dashboard`, the description *SenseCloud S19 IoT Cold Storage Dashboard*, the entry point `main.js`, the start script `electron .` and the Electron development dependency (`^45.6.1`).

The code visible above the terminal belongs to `dashboard2.html` and shows how the status message is selected:

- a **warning** is displayed when the sensor data is stale;
- a **temperature alert** is displayed when the air temperature is outside the required range of -2 °C to 4 °C;
- otherwise a normal message is shown with the latest reading time and the time of the last check;
- an error message is shown in the `catch` block if loading the data fails.

![Electron project initialisation in the VS Code terminal](docs/evidence/4.%20Build%20a%20Live%20Sensor%20Dashboard/Electron%20project.png)

*Figure 4.4: Initialisation of the Electron dashboard project (`npm init -y`) and the status logic in `dashboard2.html`.*

### 4.5 Dashboard with Charts and Status (dashboard2.html)

The page `dashboard2.html` was opened in the browser (served locally at `127.0.0.1:5500`). It shows the SenseCloud dashboard for **Scenario S19, Fish Market Cold Storage Monitoring**, with the required storage temperature range of **-2 °C to 4 °C**.

The page contains the following elements:

| Element | Value shown |
|---|---|
| Air Temperature | -1.0 °C |
| Humidity | 85.0 % |
| Wet-Bulb Temperature | -2.28 °C |
| Storage Status | FREEZING RISK |
| Status banner | Warning that the sensor data is stale, with the time of the last reading (12/6/2026, 5:26:13 PM) |
| Chart | *Temperature and Humidity History*, a line chart with air temperature (°C) on the left axis and humidity (%) on the right axis |
| Button | **Refresh Now** |

The chart shows how the temperature changed during testing (for example from about -6 °C to above 8 °C and back to about -1 °C), while the humidity stayed between about 85 % and 90 %.

The **Network** tab of the browser developer tools shows that the dashboard repeatedly calls the `getReadings` API with the `fetch` method. All requests returned status **200** with a response size of 2.6 kB and response times between 55 ms and 129 ms. This confirms that the dashboard obtains its data from the Sensor Data API described in Section 3. The function key in the request URL is not published.

![Dashboard with charts and the Network tab](docs/images/4.%20Build%20a%20Live%20Sensor%20Dashboard%20result/Dashboar%20with%20Network%20tab.png)

*Figure 4.5: `dashboard2.html` showing temperature, humidity, wet-bulb temperature, storage status, the history chart and the successful `getReadings` requests.*

### 4.6 Live Dashboard with Sensor Readings Table (dashboard.html)

The page `dashboard.html` is the **SenseCloud Live Dashboard** with a **live** status badge. A header panel shows *Fish Market Cold Storage*, Scenario S19, the device ID and the required temperature range of -2 °C to 4 °C.

Under **Live Sensor Overview**, two cards show the latest temperature (**0.2 °C**) and humidity (**85 %**). The **Recent Sensor Readings** table lists the received readings with their time, device ID, temperature and humidity. The newest rows are highlighted. The table contains the different test values sent from the simulator, for example 0.2 °C, 8 °C, 3 °C, -6.2 °C and 23.5 °C.

![SenseCloud Live Dashboard with recent sensor readings](docs/images/4.%20Build%20a%20Live%20Sensor%20Dashboard%20result/Dashboard.png)

*Figure 4.6: `dashboard.html` showing the live badge, the latest temperature and humidity and the recent readings table.*

## Azure SignalR

### 5.0 Create the SignalR Service

Azure SignalR Service provides the real-time push path between the cloud back end and the SenseCloud live dashboard. Instead of the dashboard repeatedly polling for new readings, updates can be pushed to connected clients as soon as new telemetry has been processed.

The service was created in the Azure Portal with the following configuration:

| Setting | Value |
|---|---|
| Resource name | `sensecloud-signalra` |
| Resource type | Azure SignalR Service |
| Subscription | Azure for Students |
| Resource group | `overobot` |
| Location | Korea Central |
| Pricing tier (SKU) | Free_F1 |
| Unit | 1 |
| Host name | `sensecloud-signalra.service.signalr.net` |
| Endpoint | `https://sensecloud-signalra.service.signalr.net` |
| Provisioning status | Succeeded |
| Data plane stopped | false |

The Free_F1 tier was selected because it is sufficient for this course project. The service was placed in the same region as the Azure Functions (Korea Central) and in the same resource group as the other project resources.

The Overview page below shows the deployed `sensecloud-signalra` resource with a status of **Succeeded**, the Korea Central location, the `Free_F1` SKU and the service endpoint. The Monitoring section shows a client connection (Client = 1) to the service.

![Azure SignalR resource overview](docs/evidence/5.%20Azure%20SignalR/SignalR%20resource.png)

### 5.1 Retrieve the Connection String

After the SignalR service was created, its connection string was obtained from **Settings → Connection strings** in the `sensecloud-signalra` resource. This string allows the back-end Azure Functions to authenticate with the service and send real-time messages to the dashboard.

The Connection strings page offers three options:

| Option | Description | State in this project |
|---|---|---|
| For access key | Connection string built from the service endpoint and an access key (Primary or Secondary) | **Primary** key selected; string revealed with *Show Connection String* |
| For managed identity | Connection string using `AuthType` with a system-assigned or user-assigned identity | **System assigned** shown (not used) |
| For Microsoft Entra application | Requires Application (client) ID, Directory (tenant) ID and Client secret | Fields left empty (not used) |

The **access-key** connection string (Primary) was used for this project, as it is the simplest option for the course lab. The managed-identity and Microsoft Entra options were not configured.

The service endpoint contained in the connection string is `https://sensecloud-signalra.service.signalr.net`, which matches the endpoint shown on the resource Overview page.

![Azure SignalR connection strings page](docs/evidence/5.%20Azure%20SignalR/Connection%20strings.png)

### Configure the Connection String in the Function App

The SignalR access-key connection string was added to the Azure Function App `st19-2026512835` as an application setting. This lets the Azure Functions connect to the SignalR service without storing the value in the source code.

In the Azure Portal, the setting was created under **Function App → Settings → Environment variables → App settings → Add**:

| Field | Value |
|---|---|
| Function App | `st19-2026512835` |
| Setting name | `AzureSignalRConnectionString` |
| Setting value | SignalR access-key connection string (`Endpoint=https://sensecloud-signalra.service.signalr.net;AccessKey=...`) |
| Deployment slot setting | Not selected |

The App settings list of the Function App also contains the other configuration entries used by the project, such as `AzureWebJobsStorage`, `CosmosDbConnection`, `IoTHubConnection` and `IoTHubEventHubName`.

![Function App application setting for the SignalR connection string](docs/evidence/5.%20Azure%20SignalR/AzureSignalRConnectionString%20.png)

### Configure the Connection String in the Function App

The SignalR access-key connection string was added to the Azure Function App `st19-2026512835` as an application setting. This lets the Azure Functions connect to the SignalR service without storing the value in the source code.

In the Azure Portal, the setting was created under **Function App → Settings → Environment variables → App settings → Add**:

| Field | Value |
|---|---|
| Function App | `st19-2026512835` |
| Setting name | `AzureSignalRConnectionString` |
| Setting value | SignalR access-key connection string (`Endpoint=https://sensecloud-signalra.service.signalr.net;AccessKey=...`) |
| Deployment slot setting | Not selected |

The App settings list of the Function App also contains the other configuration entries used by the project, such as `AzureWebJobsStorage`, `CosmosDbConnection`, `IoTHubConnection` and `IoTHubEventHubName`.

![Function App application setting for the SignalR connection string](docs/evidence/5.%20Azure%20SignalR/AzureSignalRConnectionString%20.png)

### Create the `negotiate` Function

Browser clients cannot connect to Azure SignalR directly in Serverless mode without first obtaining a connection URL and a short-lived access token. For this purpose, an HTTP-triggered Azure Function named `negotiate` was added to the Function App `st19-2026512835`. The dashboard can call this function to receive the SignalR endpoint and token for the `sensors` hub.

The Function App Overview shows the three project functions, all in the **Enabled** state:

| Function | Trigger | Status |
|---|---|---|
| `processTelemetry` | Event Hub | Enabled |
| `getReadings` | HTTP | Enabled |
| `negotiate` | HTTP | Enabled |

![Function App overview showing the negotiate function](docs/evidence/5.%20Azure%20SignalR/negotiate%20function.png)


#### Function code (`index.js`)

The function code reads the connection information provided by the binding and returns it to the caller as JSON:

- It logs the start of the function.
- It checks that the connection information, URL and access token exist, and raises an error if any is missing.
- It returns HTTP status 200 with the `url` and `accessToken` in the response body.
- It includes CORS response headers (`Access-Control-Allow-Origin: *`, `Access-Control-Allow-Methods: GET, POST, OPTIONS`, `Access-Control-Allow-Headers: Content-Type`).
- If an error occurs, it logs the error and returns an HTTP 500 response.

![negotiate function index.js](docs/evidence/5.%20Azure%20SignalR/negotiate%20function%20index.js.png)

#### Function bindings (`function.json`)

The `negotiate` function is configured with the following bindings:

| Binding | Type | Direction | Key settings |
|---|---|---|---|
| `req` | `httpTrigger` | in | `authLevel: anonymous`, methods `get` and `post`, route `negotiate` |
| `res` | `http` | out | HTTP response |
| `connectionInfo` | `signalRConnectionInfo` | in | `hubName: sensors`, `connectionStringSetting: AzureSignalRConnectionString` |

The `signalRConnectionInfo` input binding generates the SignalR client URL and access token automatically, using the connection string stored in the `AzureSignalRConnectionString` application setting.

The Test/Run panel in the Azure Portal returned **200 OK** with a JSON response containing the SignalR client URL for the `sensors` hub (`https://sensecloud-signalra.service.signalr.net/client/?hub=sensors`) and an access token. The function log shows that the `negotiate` function started and that the invocation **succeeded**.

![negotiate function.json and test result](docs/evidence/5.%20Azure%20SignalR/negotiate%20function.json.png)

## Email Alerts with Event Grid and Logic Apps

The existing data paths (the Blob Storage archive and the path through `processTelemetry`, Cosmos DB and SignalR) continue to run unchanged. The alert path adds three components:

- **Azure Event Grid**, a managed publish-subscribe service. IoT Hub publishes an event for every telemetry message, and an event subscription decides which events are forwarded. Only readings above 4 °C are passed on.
- **Azure Logic App `hot-temp-alert`**, a workflow that receives the event over HTTP and then sends an email.
- **IoT Hub route `RouteToEventGrid`**, which IoT Hub creates automatically when the event subscription is added.

### Register the Event Grid Resource Provider

An Azure subscription must register a service's resource provider before it can create that service's resources. A new Azure for Students subscription usually has not registered Event Grid yet, so this was the first step of the alert setup.

The subscription was opened from the Azure Portal by typing **Subscriptions** in the search bar and selecting the **Azure for Students** subscription. The Overview page shows that the subscription status is **Active** and that it uses the **Azure Plan**. The **Settings → Resource providers** page of this subscription is used to register the Event Grid provider.

| Item | Value |
|---|---|
| Subscription | Azure for Students |
| Status | Active |
| Plan | Azure Plan |
| Portal location for registration | Settings → Resource providers |

![Azure for Students subscription overview](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Azure%20for%20Students.png)
## Email Alerts with Event Grid and Logic Apps

The existing data paths (the Blob Storage archive and the path through `processTelemetry`, Cosmos DB and SignalR) continue to run unchanged. The alert path adds three components:

- **Azure Event Grid**, a managed publish-subscribe service. IoT Hub publishes an event for every telemetry message, and an event subscription decides which events are forwarded. Only readings above 4 °C are passed on.
- **Azure Logic App `hot-temp-alert`**, a workflow that receives the event over HTTP and then sends an email.
- **IoT Hub route `RouteToEventGrid`**, which IoT Hub creates automatically when the event subscription is added.

### Register the Event Grid Resource Provider

An Azure subscription must register a service's resource provider before it can create that service's resources. A new Azure for Students subscription usually has not registered Event Grid yet, so this was the first step of the alert setup.

The subscription was opened from the Azure Portal by typing **Subscriptions** in the search bar and selecting the **Azure for Students** subscription. The Overview page shows that the subscription status is **Active** and that it uses the **Azure Plan**. The **Settings → Resource providers** page of this subscription is used to register the Event Grid provider.

| Item | Value |
|---|---|
| Subscription | Azure for Students |
| Status | Active |
| Plan | Azure Plan |
| Portal location for registration | Settings → Resource providers |

![Azure for Students subscription overview](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Azure%20for%20Students.png)

To register the provider, the **Resource providers** page was opened from **Settings → Resource providers** in the Azure for Students subscription, and the list was filtered by searching for `eventgrid`. The result shows that the **Microsoft.EventGrid** resource provider has the status **Registered**. The subscription can therefore create Event Grid resources, which is required before the Event Grid event subscription for IoT Hub can be added.

| Item | Value |
|---|---|
| Subscription | Azure for Students |
| Portal location | Settings → Resource providers |
| Search filter | `eventgrid` |
| Resource provider | `Microsoft.EventGrid` |
| Status | Registered |
| Registration policy | RegistrationRequired |

![Microsoft.EventGrid resource provider registered](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Microsoft.EventGrid.png)

### Create the Logic App

The alert workflow was built as an Azure Logic App using the **Consumption** plan in the `overobot` resource group (Korea Central, Azure for Students subscription). The Logic Apps list shows the workflow `fish-market-cold-storage-temp` in the **Enabled** state, together with a second Logic App, `hot-temp-alert2`.

| Logic App | Status | Plan | Resource group | Location |
|---|---|---|---|---|
| `fish-market-cold-storage-temp` | Enabled | Consumption | `overobot` | Korea Central |
| `hot-temp-alert2` | Enabled | Consumption | `overobot` | Korea Central |

![Logic Apps list](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Logic%20App.png)

#### Workflow design

The workflow `fish-market-cold-storage-temp` has two steps in the Logic app designer:

1. **When an HTTP request is received** receives the event that Event Grid sends. The trigger accepts all HTTP methods and uses a request body JSON schema describing an array of event objects with the properties `id`, `topic`, `subject`, `eventType`, `eventTime` and `data`.
2. **Send an email (V2)** sends the alert through the Outlook.com connector.

![Logic app designer HTTP trigger](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Logic%20app%20designer%20HTTP%20trigger.png)

#### Email action

The email action uses a connection to **Outlook.com**. Its content is built from values in the trigger body:

| Field | Content |
|---|---|
| Subject | `[S19] FishStore ALERT:` followed by the temperature (°C) and humidity (%) from the event |
| Body | "SenseCloud S19 - Fish Market Cold Storage – High temperature alert", then the device, temperature (°C), humidity (%) and the time in KST (converted with `convertTimeZone`) |
| Closing line | "Threshold: 4°C. Check the dashboard for live readings." |
| Importance | Normal |

![Logic app designer email action](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Logic%20app%20designer%20email%20action.png)

### Create the Event Grid Subscription

An Event Grid event subscription was created on the IoT Hub `overobot-iot` (opened from **IoT Hub → Events**) with the name `hot-temp-to-logicapp`. It forwards only the telemetry events that exceed the temperature threshold to the Logic App webhook.

| Setting | Value |
|---|---|
| Event subscription name | `hot-temp-to-logicapp` |
| Topic | IoT Hub `overobot-iot` |
| Filter to event types | Device Telemetry |
| Event schema | EventGridSchema |
| Subject filtering | Not enabled |
| Advanced filter key | `data.body.temperature` |
| Advanced filter operator | Number is greater than |
| Advanced filter value | `4` |
| Advanced filtering on arrays | Enabled |
| Endpoint type | Web Hook (Logic App HTTP trigger URL) |

Only events that match **all** filters are delivered. Because the filter is `data.body.temperature > 4`, an event reaches the Logic App only when the temperature in the telemetry message is above 4 °C, which is the "TOO WARM" threshold of the dashboard. Event Grid can read the temperature from `data.body` because the device sends its telemetry as JSON.

![Event Grid subscription hot-temp-to-logicapp](docs/evidence/6.%20Event%20Grid%20and%20Logic%20Apps/Event%20Subscriptions.png)

### Test Result: Triggering the Alert from Wokwi

To test the alert path, the temperature of the simulated DHT22 sensor was raised in the Wokwi simulator (project **DHT22temp fish final**). In the **Editing DHT22** panel the temperature was set to **8.0 °C** (humidity 85.0 %), which is above the 4 °C threshold used by the Event Grid filter (`data.body.temperature > 4`).

The ESP32-S3 firmware then published telemetry messages to Azure IoT Hub. The serial monitor shows each message as `[SENT] Telemetry message`, with a JSON payload containing the device ID `st19-2026512835`, the scenario `S19`, the temperature, the humidity, a message counter (`msgCount`) and a timestamp.

| Message count | Temperature (°C) | Humidity (%) |
|---|---|---|
| 3 | 8.00 | 90.00 |
| 4 | 8.00 | 85.00 |
| 5 | 8.00 | 85.00 |

Because the temperature is above 4 °C, these messages match the Event Grid subscription filter and are forwarded to the Logic App, which sends the alert email.

![Wokwi test with temperature set to 8.0 °C and telemetry messages sent](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/test%20vector%201%20%26%202.png)

### Test Result: Dashboard Status for Different Temperatures

The live dashboard (`dashboard2.html`) was tested with three temperature ranges set in the Wokwi DHT22 sensor. The dashboard shows the air temperature, humidity, calculated wet-bulb temperature and a storage status, together with a temperature and humidity history chart. The required storage temperature shown on the page is -2 °C to 4 °C.

| Test | Air temperature | Humidity | Wet-bulb temperature | Storage status | Banner |
|---|---|---|---|---|---|
| 0 °C to below 4 °C | 3.0 °C | 90.0 % | 2.02 °C | CHILLED | None (Connected) |
| 4 °C or higher | 8.0 °C | 85.0 % | 6.47 °C | TOO WARM | Temperature alert (outside -2 °C to 4 °C) |
| Below 0 °C | -1.0 °C | 85.0 % | -2.28 °C | FREEZING RISK | Stale-data warning |

#### Chilled (0 °C to below 4 °C)

At 3.0 °C the dashboard shows the status **CHILLED**. The status bar shows that the dashboard is connected and displays the time of the latest reading.

![Dashboard showing CHILLED status at 3.0 °C](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/teamperatur%200%20to%204.png)

#### Too warm (4 °C or higher)

At 8.0 °C the status changes to **TOO WARM** and a red temperature alert banner appears, stating that the air temperature is outside the required -2 °C to 4 °C range. This is the same condition (temperature above 4 °C) that the Event Grid filter uses to trigger the email alert.

![Dashboard showing TOO WARM status at 8.0 °C](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/teamperatur%204%20or%20higher.png)

#### Freezing risk (below 0 °C)

At -1.0 °C the status changes to **FREEZING RISK**. In this screenshot a yellow banner also reports that the sensor data is stale, because no newer reading had arrived since the last one at 5:26:13 PM. The browser's Network tab shows the dashboard repeatedly calling the `getReadings` function, with every request returning HTTP **200**.

![Dashboard showing FREEZING RISK status at -1.0 °C with getReadings requests](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/teamperatur%20bellow%200.png)

### Test Result: Live Sensor Dashboard (`dashboard.html`)

The first version of the dashboard (`dashboard.html`, titled **SenseCloud Live Dashboard**) was also tested with the same sensor values. It shows the scenario information (S19, Fish Market Cold Storage, required temperature -2 °C to 4 °C), two overview cards for the latest temperature and humidity, and a **Recent Sensor Readings** table with the time, device ID, temperature (°C) and humidity (%) of each reading, newest first.

| Test | Temperature card | Humidity card | Newest table row |
|---|---|---|---|
| 0 °C to below 4 °C | 3 °C | 90 % | 5:22:30 PM, `st19-2026512835`, 3 °C, 90 % |
| 4 °C or higher | 8 °C | 85 % | 5:23:44 PM, `st19-2026512835`, 8 °C, 85 % |

#### Temperature 3 °C

With the sensor set to 3 °C, the overview cards show **3 °C** and **90 %**, and the table lists the matching readings from device `st19-2026512835`.

![Live dashboard showing 3 °C and 90 % humidity](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/teamperatur%200%20to%204.0.png)

#### Temperature 8 °C

After the temperature was raised to 8 °C, the overview cards update to **8 °C** and **85 %**. The newest table row shows the 8 °C reading received at 5:23:44 PM. This reading is above the 4 °C threshold used by the Event Grid filter for the email alert.

![Live dashboard showing 8 °C and 85 % humidity](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/teamperatur%204%20or%20higherr.png)

### Test Result: Logic App Run and Alert Email

After the temperature was raised to 8 °C in Wokwi, the Event Grid subscription forwarded the telemetry event to the Logic App `fish-market-cold-storage-temp`, which sent the alert email.

#### Logic App run history

The Logic App Overview shows the workflow as **Enabled** (1 trigger, 1 action, stateful) with **6 successful and 0 failed runs in the last 24 hours**. The **Run history** tab lists the runs triggered during the test, all with the status **Succeeded**:

| Start time (local) | Status | Duration |
|---|---|---|
| 12/6/2026, 5:24:15 PM | Succeeded | 2.82 seconds |
| 12/6/2026, 5:23:40 PM | Succeeded | 1.59 seconds |
| 12/6/2026, 5:23:08 PM | Succeeded | 2.92 seconds |
| 12/6/2026, 2:42:06 PM | Succeeded | 1.77 seconds |
| 12/6/2026, 2:13:35 PM | Succeeded | 1.27 seconds |
| 12/6/2026, 2:07:34 PM | Succeeded | 1.82 seconds |

The run history also contains earlier runs from 12/4 and 12/5/2026, some of which failed during development and testing before the final configuration worked.

![Logic App run history](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/run%20history.png)

#### Alert email

The alert email was delivered with the subject **`[S19] FishStore ALERT: 8 °C, 85 %`** on Sunday, 6 December 2026 at 5:23 PM. Its body contains the title "SenseCloud S19 - Fish Market Cold Storage – High temperature alert", the device ID `st19-2026512835`, the temperature (8 °C), the humidity (85 %), the time in KST (2026-12-06 17:23:40) and the line "Threshold: 4°C. Check the dashboard for live readings."

The time in the email (17:23:40) matches the Logic App run that started at 5:23:40 PM. In the Gmail inbox, the message was placed in the **Spam** folder, because it was sent from an Outlook.com account through the Logic App connector; it can be marked as "Not spam" so that future alerts arrive in the inbox.

![Alert email received](docs/images/6.%20Event%20Grid%20and%20Logic%20Apps%20result/email%20inbox.png)


## 9. Problems Encountered and Solutions

| No. | Problem                                             | Solution                                                                                 |
| --- | --------------------------------------------------- | ---------------------------------------------------------------------------------------- |
| 1   | Missing DHT sensor library during ESP32 development | Updated the sensor library and adjusted the firmware implementation.                     |
| 2   | Azure Function API returned HTTP 404                | Checked the function route, deployment, and endpoint configuration.                      |
| 3   | Dashboard history API returned HTTP 401             | Corrected the Function Key configuration and API request.                                |
| 4   | SignalR negotiation and connection problems         | Checked the negotiate endpoint, connection information, and SignalR configuration.       |
| 5   | Real-time dashboard integration challenges          | Integrated the Microsoft SignalR JavaScript client and configured the client connection. |

## 10. Repository Structure

The GitHub repository is organized into separate directories for firmware, Azure Functions, dashboard development, Logic Apps, and project documentation. This structure makes the project source code, configuration files, and implementation evidence easier to access and maintain.

```text
cloud-final-2026512835/
│
├── firmware/
│   ├── boot_app0.bin
│   ├── build.options.json
│   ├── flash_args
│   ├── partitions.csv
│   ├── sdkconfig
│   ├── sketch_nov28a.ino
│   ├── sketch_nov28a.ino.bin
│   ├── sketch_nov28a.ino.bootloader.bin
│   ├── sketch_nov28a.ino.elf
│   ├── sketch_nov28a.ino.map
│   ├── sketch_nov28a.ino.merged.bin
│   └── sketch_nov28a.ino.partitions.bin
│
├── functions/
│   ├── processTelemetry/
│   │   ├── index.js
│   │   └── function.json
│   │
│   ├── negotiate/
│   │   ├── index.js
│   │   └── function.json
│   │
│   └── getReadings/
│       ├── index.js
│       └── function.json
│
├── dashboard/
│   ├── dashboard.html
│   ├── dashboard2.html
│   ├── main.js
│   └── package.json
│
├── logicapp/
│   └── workflow.json
│
├── docs/
│   ├── evidence/
│   │   ├── 1.0 iot-hub/
│   │   ├── 1.1 storage/
│   │   ├── 2 function & cosmos db/
│   │   ├── 3.Build a Sensor Data API/
│   │   ├── 4. Build a Live Sensor Dashboard/
│   │   ├── 5. Azure SignalR/
│   │   ├── 6. Event Grid and Logic Apps/
│   │   └── architecture.png
│   │
│   └── images/
│       ├── 1.0 iot hub result/
│       ├── 1.1 storage result/
│       ├── 2.function & cosmos db result/
│       ├── 3.Build a Sensor Data API result/
│       ├── 4. Build a Live Sensor Dashboard result/
│       ├── 6. Event Grid and Logic Apps result/
│       └── architecture.png
│
├── README.md
└── .gitignore
```

### Directory Description

| Directory / File | Description |
|---|---|
| `firmware/` | ESP32-S3 firmware source code, configuration files, and compiled build outputs. |
| `functions/processTelemetry/` | Azure Function responsible for processing incoming sensor telemetry. |
| `functions/negotiate/` | HTTP-triggered Function for SignalR client connection negotiation. |
| `functions/getReadings/` | HTTP-triggered Function for retrieving historical sensor readings. |
| `dashboard/` | HTML dashboard, JavaScript application logic, and Electron package configuration. |
| `logicapp/` | Logic Apps workflow configuration. |
| `docs/evidence/` | Screenshots documenting Azure resource configuration and project implementation. |
| `docs/images/` | Project result images and architecture diagrams. |
| `README.md` | Main project documentation. |
| `.gitignore` | Specifies files and directories excluded from Git tracking. |

**Note:** The repository structure reflects the files and folders listed in the GitHub repository. Binary firmware build outputs are included as listed; they are generated files rather than source code.
```

## 11. Evidence and Screenshots

The following screenshots provide evidence of the implementation, configuration, and testing of the SenseCloud S19 project. These screenshots are organized in the `docs/evidence/` directory.

| No. | Required Screenshot | Status |
|---|---|---|
| 1 | Wokwi serial monitor showing messages sent | To add |
| 2 | IoT Hub Overview or Metrics showing messages received | To add |
| 3 | Blob Storage container with archived files | To add |
| 4 | Cosmos DB Data Explorer showing a document with derived metric and status | To add |
| 5 | Function log stream showing `processTelemetry` running | To add |
| 6 | Dashboard showing live data, status colour, and widget | To add |
| 7 | Logic App alert email | To add |
| 8 | Azure Monitor silent-device alert email | To add |
| 9 | Extension working | To add |
| 10 | Cost Management showing remaining Azure credit | To add |

### 11.1 Security of Evidence

All screenshots must be reviewed before submission. Sensitive information must be blurred or removed, including:

- Azure access keys
- Passwords
- Connection strings
- Azure Function keys
- SignalR access tokens
- Other confidential credentials

Only screenshots that do not expose sensitive information should be included in the public GitHub repository.

## 12. Demo Video

A demonstration video of no more than five minutes will present the complete SenseCloud S19 project workflow.

The demonstration should show the following stages:

1. Wokwi ESP32-S3 and DHT22 sensor simulation.
2. Sensor telemetry transmission to Azure IoT Hub.
3. Azure cloud data processing.
4. Sensor data storage in Azure Cosmos DB.
5. Real-time updates on the SenseCloud dashboard.
6. Automated temperature alert email through Azure Logic Apps.

**Demo Video:** [Add your unlisted YouTube or Google Drive link here]

## 13. GitHub Repository

The complete project source code and documentation are maintained in the following GitHub repository.

**Repository Name:** `cloud-final-2026512835`

**Repository URL:** https://github.com/mdAL-Amin/cloud-final-2026512835

The repository contains the following project materials:

- ESP32-S3 firmware and Wokwi simulation files
- Azure Functions source code
- Sensor data API implementation
- HTML and JavaScript dashboard files
- Azure SignalR negotiation Function
- Logic Apps workflow configuration
- Project architecture and implementation evidence
- README documentation and configuration files

## 14. Security and Configuration

Security is an important consideration when managing the SenseCloud S19 project source code and Azure resources.

The following files and information must not be uploaded to a public GitHub repository:

- `local.settings.json`
- Azure connection strings
- IoT Hub device keys
- Azure Function keys
- SignalR access tokens
- Passwords and other private credentials
- Environment-specific secret files

The `.gitignore` file is configured to exclude sensitive local configuration files and unnecessary dependencies.

Example `.gitignore` entries:

```gitignore
local.settings.json
.env
.env.*
node_modules/
*.key
*.pem
*.log
.DS_Store
Thumbs.db
```

**Security Note:** Never publish actual credentials in source code, screenshots, documentation, or configuration examples. Use placeholders for sensitive values.

## 15. Conclusion

SenseCloud S19 demonstrates the integration of IoT hardware and Microsoft Azure cloud services for fish-market cold-storage monitoring.

By combining ESP32-S3 sensor telemetry, Azure IoT Hub, Azure Functions, Azure Cosmos DB, Azure SignalR, Event Grid, and Logic Apps, the project supports sensor data processing, historical storage, real-time dashboard monitoring, and automated email notifications.

The system provides a cloud-based approach to observing cold-storage environmental conditions and identifying situations that require attention.

This project also demonstrates the practical application of IoT communication, cloud computing, serverless processing, database integration, real-time communication, and workflow automation.
