# mOS roadmap

## M0 — Foundation
- [x] ESP-IDF scaffold targeting XIAO ESP32S3.
- [x] Mission Link packet codec separated from radio driver.
- [x] Draft frame specification and compatibility statement.
- [ ] Build and run on actual board.
- [x] Add codec tests, host-test workflow, and a fixed golden test vector.

## M1 — Mission Link compatibility first
- [ ] Review and freeze a versioned packet format.
- [x] Add host-testable transport orchestration for queued frame preparation, TX result reporting, receive dispatch, and ACK frame generation.
- [ ] Add hardware radio adapter and radio status/error handling.
- [ ] Integrate exact SX1262 board and verified pin mapping.
- [x] Add text-message creation and nonzero message-ID generation.
- [x] Add bounded volatile outgoing queue and explicit delivery-state model.
- [x] Add bounded receive inbox with sender-scoped duplicate suppression.
- [x] Add host-testable receive frame validation, destination filtering, and duplicate-aware ACK recommendation.
- [ ] Integrate receive helper with radio transport and implement ACK handling.
- [x] Define draft empty-payload ACK wire format and validate peer/message correlation.
- [ ] Integrate ACK helpers with hardware radio transport, retries/backoff, and end-to-end delivery path.
- [ ] Demonstrate text delivery through a stationary node.

## M2 — Watch basics
- [ ] Confirm display, touch/buttons, battery, and charging hardware.
- [x] Add display/input abstraction (canvas, gestures) and home screen (host-tested; no hardware driver yet).
- [x] Add a driver-independent configurable screen idle-timeout policy (30-second default) with host tests.
- [x] Add Messages and read-only Settings apps and the inactive App Store entry (host-tested). [ ] Clock app and Contacts.
- [x] Show node ID, radio state, signal metrics, and delivery status in the UI (host-tested with fake device data; needs firmware glue).

## M3 — Reliability and security
- [ ] Define routing and store-and-forward.
- [x] Add host-testable ACK retry/backoff scheduler.
- [ ] Add retry metadata persistence, message expiry, and end-to-end reliability testing.
- [ ] Design authenticated pairing and end-to-end encryption before private messaging.
- [ ] Add power-aware receive windows.
- [ ] Test multi-node delivery, weak links, restarts, and expiry.

## M4 — Platform features
- [ ] OTA updates with integrity verification and rollback.
- [ ] App lifecycle/API and permission model.
- [ ] Signed app packages and store after APIs stabilize.
- [ ] Keep companion phone app optional for core operation.

## M5 — CSY built-in application
- [ ] Define a small native mOS application interface and launcher registration for built-in apps.
- [ ] Confirm the exact XIAO ESP32-S3 display AIO, resolution, input method, flash, and PSRAM configuration.
- [ ] Design CSY's compact native screens and navigation for that hardware.
- [ ] Define secure device pairing, credential storage, and Wi-Fi connection behavior with the CSY backend.
- [ ] Implement read-only account/collection views first, then add supported interactive features.
- [ ] Add API/client compatibility checks and mandatory-update handling through a verified firmware/app update mechanism.
- [ ] Include CSY in the default mOS build and test offline, reconnect, low-memory, and update-required behavior on hardware.

## Open hardware decisions
- Exact XIAO variant and SX1262 carrier/module revision.
- Display model, resolution, interface, touch controller, and pins.
- Battery capacity, charging/protection circuit, and enclosure dimensions.
- Antenna type and placement.
- Canadian radio-compliance review for selected band, module, antenna, and settings.
