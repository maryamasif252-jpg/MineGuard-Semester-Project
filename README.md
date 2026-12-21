# Mine Guard

A C++11 Coal Mine Safety and Crew Management System developed for Sor Range Colliery, Quetta as a Fundamentals of Computer Programming (C++) semester project at NUST Balochistan Campus (Department of Artificial Intelligence).

## Features (12 Modules)
- Role-based login with password encoding, lockout, and policy checks (Safety Officer, Supervisor, Guest)
- Miner tag decoder and validator (weighted mod-11 check character)
- Dynamic worker registry (`new` / `delete[]`) with add, edit, delete, and `rejected.txt` logging
- Four-mode worker search including recursive wildcard tag matching
- 24-hour methane gas monitor with sensor failure repair and section status classification
- Worker medical and rest fitness screening
- Section priority ranking and 2D crew demand tracking
- Crew assignment engine with rescue standby, restricted caps, and Foreman checks
- Recursive optimal oxygen cylinder planner and interactive calculator
- Recursive DFS safe escape route planner (`escape_DDMM.txt`)
- Append-only daily audit log (`mine_log.txt`) and cross-user protected undo stack
- Five-part shift report (`shift_report_DDMM_S.txt`) with pointer-sorted rankings

## How to Compile and Run
Keep `MineGuard.cpp` in the same folder as the six input files (`users.txt`, `workers.txt`, `gas_log.txt`, `sections.txt`, `crew_requests.txt`, `tunnels.txt`), then run:

g++ -std=c++11 MineGuard.cpp -o MineGuard
./MineGuard

## Authors
- Mariam Asif (CMS ID: 601024)
- Eshita Gelra (CMS ID: 621019)
