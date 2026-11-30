---
version: 0.0.1
---

## model

+-------------------+--------+---------+-----+
| id                | type   | default | max |
+===================+========+=========+=====+
| directory         | string |         | 512 |
| message           | string |         | 512 |
| isRunning         | bool   | 0       |     |
| isCacheReady      | bool   | 0       |     |
| numRecords        | int    | 0       |     |
| isUpdating        | bool   | 0       |     |
| footer            | string |         | 512 |
| isRemoteReachable | bool   | 1       |     |
| exitCode          | int    | 0       |     |
+-------------------+--------+---------+-----+
