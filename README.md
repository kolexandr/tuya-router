## Setup

```
git clone [url]
```

```
cp -r tuyad rutos/package
cp -r libtuya-iot-core-sdk rutos/package
cp -r vuci-app-tuyad-api rutos/package/feeds/vuci
```

```
make menuconfig
```

Enable all packages and vuci api

```
make package/tuyad/compile
make package/feeds/vuci/vuci-app-tuyad-api/compile
```

Transfer all ipk packages to router:/tmp, install with opkg install ...

## Init and config

Tuyad exposes start_service, reload trigger when changing configurations, reload_service

Config values include product_id, device_id, device_secret, enable (for procd running)

## Endpoints

The program has several endpoints for config manipulations and for program actions.

### Config endpoints:

```
GET (router_ip)/api/tuyad_c/config - to see all config
```

```
PUT (router_ip)/api/tuyad_c/config/tuya_sct - to change different configurations

Body example:

{
    "data" : {"product_id": "example223123"}
}
```

### Program actions

```
GET (router_ip)/api/tuyad_f/status - check status of the program (running or not)
```

```
POST (router_ip)/api/tuyad_f/actions/start (start the program)

Without body
```

```
POST (router_ip)/api/tuyad_f/actions/stop (stop the program)

Without body
```

## Additional

-Check for min string of credentials is 5 and max is 100. 

-Logging is implemented by syslog, can be viewed by logread

-Tuya SDK is downloaded from github directly, applying patches automatically