# Host API

Contract between host software and device firmware.

## Transport

| Transport | Use case | Status |
|-----------|----------|--------|
| USB serial | Bench config | TBD |
| TCP / HTTP | On-device web UI or SDK | TBD |
| Bluetooth | Mobile config | TBD |

## Message categories

- **Telemetry** — fix type, accuracy, satellites, uptime
- **Configuration** — mode, NTRIP credentials, output ports
- **Command** — reset, survey-in (base), start/stop log
- **File transfer** — log pull, firmware image

## API surface (draft)

Document endpoints or binary frame format here as defined.

```
GET  /api/v1/status
POST /api/v1/config
POST /api/v1/firmware
```

## Versioning

- API version in responses
- Backward compatibility policy TBD

---

#status/draft
