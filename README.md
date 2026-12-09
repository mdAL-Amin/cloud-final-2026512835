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
