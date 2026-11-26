# Computer Networks Practicals – C++ Source Files

This pack contains short, study-friendly C++ implementations for the practical algorithms in Assignments 3–7 supplied in the chat.

## What's included

### Assignment 3 – Error Detection and Correction
- `parity_check.cpp` – 4x4 data with two-dimensional even parity; detects and corrects a single-bit error in the 5x5 transmitted matrix.
- `crc.cpp` – calculates CRC using modulo-2/XOR division, checks the received codeword, and includes a trial-based single-bit correction attempt as in the supplied practical. Standard CRC itself is an error-detection technique.
- `hamming_code.cpp` – generates even-parity Hamming code, calculates the syndrome, and corrects a single-bit error.

### Assignment 4 – Sliding Window / ARQ
- `stop_and_wait.cpp` – one frame at a time; retries the current frame after simulated loss.
- `go_back_n.cpp` – sends a window of frames; after a loss, retransmits from the first lost frame.
- `selective_repeat.cpp` – sends a window, remembers received frames, skips them on later passes, and delivers frames in order.

### Assignment 5 – Subnet Calculator
- `subnet_calculator.cpp` – calculates borrowed bits, new CIDR, subnet mask, block size, network ID, usable host range, and broadcast address.

### Assignment 6 – Routing Algorithms
- `distance_vector.cpp` – Bellman-Ford-style distance-vector updates until the routing tables converge.
- `link_state.cpp` – Dijkstra's algorithm from each router; displays shortest cost and next hop.

### Assignment 7 – Socket Programming (Windows Winsock)
- `tcp_server.cpp`
- `tcp_client.cpp`
- `udp_server.cpp`
- `udp_client.cpp`

The TCP and UDP programs use port **8081** and localhost (`127.0.0.1`) so they can be tested on one Windows computer.

## Compile and run (Windows PowerShell in VS Code)

For Assignments 3–6, open a terminal in the relevant folder and compile the selected file:

```powershell
g++ -std=c++17 -Wall -Wextra filename.cpp -o filename.exe
.\filename.exe
```

Examples:

```powershell
g++ -std=c++17 parity_check.cpp -o parity_check.exe
.\parity_check.exe

g++ -std=c++17 distance_vector.cpp -o distance_vector.exe
.\distance_vector.exe
```

### Assignment 7 – TCP

Compile the server and client separately. Winsock requires linking `ws2_32`:

```powershell
g++ -std=c++17 tcp_server.cpp -o tcp_server.exe -lws2_32
g++ -std=c++17 tcp_client.cpp -o tcp_client.exe -lws2_32
```

1. Open Terminal 1 and run `.\tcp_server.exe`.
2. Open Terminal 2 and run `.\tcp_client.exe`.
3. The server accepts one client, receives one message, sends one reply, and exits.

### Assignment 7 – UDP

```powershell
g++ -std=c++17 udp_server.cpp -o udp_server.exe -lws2_32
g++ -std=c++17 udp_client.cpp -o udp_client.exe -lws2_32
```

1. Open Terminal 1 and run `.\udp_server.exe`.
2. Open Terminal 2 and run `.\udp_client.exe`.
3. The server receives one datagram, sends a reply, and exits.

## Sample inputs

### `parity_check.cpp`
First enter 16 data bits, for example:

```text
1 0 1 1
0 1 0 1
1 1 0 0
0 0 1 1
```

Then enter all 25 bits of the displayed 5x5 matrix. To test a single-bit error, change exactly one bit before entering the matrix.

### `crc.cpp`

```text
Data:      110101
Generator: 1011
```

The generated remainder should be `111` and codeword `110101111`. Enter the codeword unchanged to test the no-error case, or change one bit to test error detection/correction attempt.

### `hamming_code.cpp`

```text
Number of data bits: 4
Data bits: 1 0 1 1
```

The generated Hamming code should be `0110011`. Enter `0 1 1 1 0 1 1` to simulate an error at bit position 4.

### `subnet_calculator.cpp`

```text
192 168 1 0 24 4
```

This represents `192.168.1.0/24` split into 4 subnets. It produces `/26`, 64 addresses per subnet, and 62 usable hosts per subnet.

### Assignment 7

The TCP/UDP programs do not ask for terminal input; they send fixed demonstration messages. Start each server before its corresponding client.

## Notes

- The programs are kept short for practical-exam study and use fixed example topologies where the assignment does so.
- Random frame-loss simulations (ARQ) can produce different outputs each run.
- Assignment 7 uses **Windows Winsock** (`winsock2.h`). Compile it on Windows with MinGW g++ and `-lws2_32`; it will not compile unchanged on Linux/macOS.
- In the subnet calculator, enter the IP as four octets followed by CIDR and subnet count, separated by spaces.
- These are educational simulations, not full production networking stacks. In particular, the CRC file's bit-flip search is an extra demonstration; CRC itself detects errors rather than correcting them.
