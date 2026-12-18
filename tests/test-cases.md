# Test Cases

| Test | Expected Result |
|---|---|
| Create routers and connections | Network topology is displayed |
| Find route using BFS | Minimum-hop route is returned |
| Find route using Dijkstra | Minimum-latency route is returned |
| Disable a connection | Connection is removed |
| Recalculate route | Updated route is returned |
| Disable the same connection again | Error is displayed |
| Use an invalid router ID | Error is displayed |
| Find route to disconnected router | No route found |
