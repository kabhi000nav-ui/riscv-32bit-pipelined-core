# 32-bit RISC-V (RV32I + M) 5-Stage Pipelined Processor
 
A 32-bit **RISC-V** processor with a **5-stage pipeline**, written in plain Verilog. It runs the RV32I base instructions listed below and the full **M extension** (multiply, divide, remainder).
Data forwarding, load-use stalls and branch/jump flushing are handled by a separate **Hazard Unit**.
 
## Datapath
 
![Datapath with M extension](MILESTONE/m6/m6_M_extension.png)
 
*Red = data, blue = control, green = hazard unit, orange = pipeline registers and clock.*
 
## Vivado Schematic
 
![Vivado Schematic](MILESTONE/m6/m6_Vivado_Schematic.png)
 
## At a Glance
 
| Item | Details |
|---|---|
| ISA | RV32I subset (36 instructions) + M extension (8 instructions) |
| Pipeline | IF, ID, EX, MEM, WB |
| Hazards | forwarding (MEM and WB), load-use stall, branch/jump flush |
| Registers | 32 x 32-bit, `x0` always 0 |
| Memory | 4 KB instruction memory (loaded from a `.hex` file), 4 KB data memory |
| Language / tools | Verilog, Vivado |
 
## Supported Instructions
 
| Type | Instructions |
|---|---|
| R-type | ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND |
| I-type (ALU) | ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI |
| Loads | LB, LH, LW, LBU, LHU |
| Stores | SB, SH, SW |
| Branches | BEQ, BNE, BLT, BGE, BLTU, BGEU |
| Jumps | JAL, JALR |
| Upper immediate | LUI |
| M extension | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU |
 
Not implemented: `AUIPC`, `FENCE`, `ECALL`, `EBREAK`.
Byte and halfword access has a restriction, see [Known Limitations](#known-limitations).
 
## M Extension
 
Multiply and divide are done by a separate block, `Multi_Box`, which sits next to the ALU in the EX stage.
 
- The Control Unit sees `funct7 = 0000001` and selects the operation with `M_Box`.
- `mux7` picks the EX result: `M_ext = 0` takes `Multi_Box`, `M_ext = 1` takes the ALU.
- It uses the same forwarded operands as the ALU, so forwarding works for M instructions too.
- Every operation finishes in one clock cycle.
- Divide by zero follows the RISC-V rule: the quotient is all ones and the remainder is the dividend.
 
## Hazard Handling
 
| Hazard | Fix | Cost |
|---|---|---|
| Data hazard (result not written yet) | forward the result to the EX stage | 0 cycles |
| Load-use hazard | stall 1 cycle, then forward | 1 cycle |
| Taken branch / jump (decided in EX) | flush the 2 wrong instructions | 2 cycles |
 
A value being written back is also bypassed straight to the Decode stage.
 
## Testbench
 
[`testbench.v`](testbench.v) runs the whole processor and prints what happens in the Tcl console.
 
| Part | What it does |
|---|---|
| Clock and reset | 10 ns clock, reset held high for the first 20 ns |
| Store monitor | prints every store: instruction, address and data |
| Final `SW` tracker | follows `0030AA23` (`sw x3, 20(x1)`, the last store of `PROGRAM_3`) through Decode, Execute and Memory, with forwarding, stall and flush signals |
| Final state | after about 5000 cycles, prints the PC, all 32 registers and the first 32 data memory words, then stops |
 
The testbench does not print `PASS` or `FAIL`. Compare the printed values with the expected results below.
 
## Test Programs
 
The core was tested end to end in simulation with programs in [`Test_Files/`](Test_Files). Most have a C version, which shows the expected output, and a `.hex` file with the RISC-V machine code.
 
`MEM[n]` means data memory word `n`.
 
| Program | What it does | Expected result |
|---|---|---|
| `PROGRAM_1` | add two numbers | `x10 = 30` |
| `PROGRAM_2` | sum and maximum of an array | `MEM[21..23] = 25, 9, 16` |
| `PROGRAM_3` | largest element | `x3 = 9`, `MEM[21] = 9` |
| `PROGRAM_4` | array statistics and squares | squares in `MEM[24..31]`, `MEM[32..36] = 64, 15, 3, 4, 8` |
| `PROGRAM_5` | first 10 multiples of 12 | `MEM[16..25] = 12, 24, ... 120` |
| `PROGRAM_6` | merge multiples of 3 and 4 | `MEM[16..25] = 3, 4, 6, 8, 9, 12, 15, 16, 18, 20` |
| `PROGRAM_7` | bubble sort | `MEM[16..23] = 3, 4, 5, 7, 8, 10, 12, 15` |
| `PROGRAM_8` | Dijkstra shortest path | `MEM[16..20] = 0, 3, 1, 4, 7` |
| `PROGRAM_9` | all M instructions and divide by zero | see below |
| `LeetCode827` | Making A Large Island (recursive DFS) | `x10 = 6` |
 
`PROGRAM_9` uses `x1 = -20` and `x2 = 3`:
 
| Register | Instruction | Value |
|---|---|---|
| `x3` | MUL | -60 |
| `x4` | MULH | -1 |
| `x5` | MULHSU | -1 |
| `x6` | MULHU | 2 |
| `x7` | DIV | -6 |
| `x8` | DIVU | 1431655758 |
| `x9` | REM | -2 |
| `x10` | REMU | 2 |
| `x11` | DIV by zero | -1 |
| `x12` | REM by zero | -20 |
 
The testbench prints registers as unsigned numbers, so -1 appears as `4294967295`.
 
## How to Run
 
1. Create a Vivado project. Add `RTL.v` as a design source and `testbench.v` as a simulation source.
2. In `RTL.v`, change the `$readmemh` path inside `instruction_memory` to the `.hex` file on your computer.
3. Make sure the `.hex` file starts with two NOP lines (`00000013`). `PROGRAM_9` and `LeetCode827` already do; add them to the others.
4. Run Behavioral Simulation, then click **Run All**.
 
To see the results of `PROGRAM_4` in `MEM[32..36]`, raise the data memory print limit in the testbench from 32 to 40.
 
## Known Limitations
 
- **The PC has no reset.** It keeps counting while `reset` is high, so the first two instructions are skipped with this testbench. The two NOPs work around this.
- **Byte and halfword access works only at word-aligned addresses.** `LB`, `LBU`, `LH` and `LHU` always read the lowest part of the word. `SB` and `SH` overwrite the whole word, filling the upper bits with zeros.
- **Multiply and divide are single-cycle combinational logic.** This is fine in simulation, but the divider is likely to limit the clock speed on real hardware.
 
## Development Milestones
 
Each folder in [`MILESTONE/`](MILESTONE) has the code and diagrams of one stage of the project.
 
| Folder | Stage |
|---|---|
| `m1` | single-cycle core |
| `m2` | branches added |
| `m3` | jumps (`JAL`, `JALR`) added |
| `m4` | 5-stage pipeline |
| `m5` | hazard unit |
| `m6` | M extension and `LUI` (current) |
 
## Repository Structure
 
```
riscv-32bit-pipelined-core/
├── README.md
├── RTL.v              all modules of the design
├── testbench.v        top-level testbench
├── Test_Files/        C programs and hex machine code
├── MILESTONE/         m1 to m6, code and diagrams
└── docs/              notes on the base core
```
 
More detail on the base core (before the M extension and `LUI`):
[architecture](docs/architecture.md), [instruction set](docs/instruction_set.md), [hazard unit](docs/hazard_unit.md).
 
## Author
 
**Abhinav Kushwaha**, IIIT Kottayam
Interested in RTL design and verification.
 
