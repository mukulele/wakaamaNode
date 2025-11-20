#ifndef LWM2M_LITTLE_ENDIAN
    #if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    #define LWM2M_LITTLE_ENDIAN
    #endif
#endif
// Client mode, posix, with json and dtls
#define LWM2M_CLIENT_MODE 1
#define POSIX 1
#define LWM2M_SUPPORT_JSON 1
#define LWM2M_WITH_DTLS 0
// Enable logs
#define LWM2M_WITH_LOGS 1
// Enable additional features
#undef LWM2M_FIRMWARE_UPGRADES
#define LWM2M_DEVICE_INFO_WITH_TIME 1

/*
Mode
Wakaama supports multiple modes. At least one mode needs to be defined with CMake cache variables.
WAKAAMA_MODE_SERVER to enable LwM2M Server interfaces.
WAKAAMA_MODE_BOOTSTRAP_SERVER to enable LwM2M Bootstrap Server interfaces.
WAKAAMA_MODE_CLIENT to enable LwM2M Client interfaces.

Client Settings
Wakaama supports additional client related options. These are only available if the client mode is enabled.
WAKAAMA_CLIENT_INITIATED_BOOTSTRAP to enable LwM2M Bootstrap support in a LWM2M Client.
WAKAAMA_CLIENT_LWM2M_V_1_0: Restrict the client code to use LwM2M version 1.0
Please note: LwM2M version 1.0 is only supported by clients, while servers are backward compatible.

Data Formats
The following data formats are configurable for Wakaama:
WAKAAMA_DATA_TLV to enable TLV payload support (implicit except for LwM2M 1.1 clients)
WAKAAMA_DATA_JSON to enable JSON payload support (implicit when defining LWM2M_SERVER_MODE)
WAKAAMA_DATA_SENML_JSON to enable SenML JSON payload support (implicit for LwM2M 1.1 or greater when defining LWM2M_SERVER_MODE or LWM2M_BOOTSTRAP_SERVER_MODE)
WAKAAMA_DATA_SENML_CBOR to enable SenML CBOR payload support (implicit for LwM2M 1.1 or greater when defining LWM2M_SERVER_MODE or LWM2M_BOOTSTRAP_SERVER_MODE)
WAKAAMA_DATA_SENML_CBOR_FLOAT16_SUPPORT to enable 16-bit floating point encoding support in CBOR.
WAKAAMA_DATA_OLD_CONTENT_FORMAT to support the deprecated content format values for TLV and JSON.

CoAP Settings
WAKAAMA_COAP_RAW_BLOCK1_REQUESTS For low memory client devices where it is not possible to keep a large post or put request in memory to be parsed (typically a firmware write). This option enable each unprocessed block 1 payload to be passed to the application, typically to be stored to a flash memory.
WAKAAMA_COAP_MAX_MESSAGE_SIZE Max size of a CoAP packet including headers and options.
WAKAAMA_COAP_DEFAULT_BLOCK_SIZE CoAP block size used by CoAP layer when performing block-wise transfers. Possible values: 16, 32, 64, 128, 256, 512 and 1024. Defaults to 1024.
WAKAAMA_COAP_DEFAULT_MAX_RETRANSMIT The maximum number of retransmissions used for confirmable messages.
WAKAAMA_COAP_SEPARATE_TIMEOUT: The max time to wait between the empty ack and the separate response message.

Logging
The logging infrastructure can be configured with CMake cache variables (e.g. cmake -DWAKAAMA_LOG_LEVEL=INFO).
WAKAAMA_LOG_LEVEL: Lowest log level to be enabled. Higher levels are also enabled.
One of: DBG, INFO, WARN, ERR, FATAL, LOG_DISABLED (default)
WAKAAMA_LOG_CUSTOM_HANDLER: Set this define to provide a custom handler function for log entries. See the default implementation for details.
WAKAAMA_LOG_MAX_MSG_TXT_SIZE: The max. size of the formatted log message. This is only the message without additional data like severity and function name.

Transport
WAKAAMA_TRANSPORT: Select the implementation of the transport layer. One of:
POSIX_UDP: A simple UDP implementation using the POSIX socket API.
TINYDTLS: Use DTLS with the 'tinydtls' library.
NONE: No transport layer is provided.
If NONE is chosen, the user of Wakaama needs to implement a custom transport layer. 
Check the available implementations for more information.

Platform
WAKAAMA_PLATFORM: Select the implementation of the platform abstraction layer, one of:
POSIX: An implementation using the POSIX API.
NONE: No platform abstraction layer is provided.
If NONE is chosen, the user of Wakaama needs to implement a custom platform abstraction layer. 
Check the available POSIX implementation for more information.

Command Line
Wakaama provides a simple CLI library. It can be enabled with:
WAKAAMA_CLI: If enabled the command line library is added to Wakaama (default: disabled)

*/