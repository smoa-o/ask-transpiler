<!--
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
-->
# ask

**The Real Hardware Description Language.**

![License](https://img.shields.io/github/license/smoa-o/ask-transpiler)
![Status](https://img.shields.io/badge/status-in%20development-orange)
![Discussion](https://img.shields.io/badge/status-chat%20on%20qq-8A2BE2&tooltip=ID%3A%20183241333)

> hint: This project is the official transpiler implementation of ask language. 

---

Hardware description shouldn't feel like writing assembly for circuits. 
It shouldn't require a PhD in software engineering either. Ask strips HDL 
down to what it was meant to be -- expressive, minimal,
and unmistakably hardware.

## Example

```ask
module counter(bit clk, bit rst_n, out bits<8> cnt) {
    when (posedge clk || negedge rst_n) {
        if (!rst_n) cnt = 0;
        else cnt = cnt + 1;
    }
}
```

Verilog equivalent:
```verilog
module counter(
    input wire clk,
    input wire rst_n,
    output reg [7:0] cnt
);
    always @(posedge clk or negedge rst_n) {
        if (!rst_n) cnt <= 0;
        else cnt <= cnt + 1;
    }
endmodule
```


Same hardware. Zero boilerplate.

## Targets

| Target | Use Case |
|--------|----------|
| **Verilog** | Synthesis, FPGA |
| **C** | Simulation, verification |

Write once. Simulate and synthesize from the same source.


## Design Principles

- **Hardware-first syntax**
- **No blocking/non-blocking tax**
- **Types have width**
- **Sensitivity as scope**
- **Two targets, one source**

## Getting Started

> This project relies on CMake and a Makefile runner.

Use this project, clone it first, then:

In unix, run
```bash
make install
```

In other operating systems:

1. Make `build` directory.
2. Change directory to `build`.
3. Run `cmake ..`
4. Use your Makefile runner.

## Transform

Transform ask source to iverilog, run:
```bash
askt <ask-source> -v <out-verilog>
```

Transform ask source to C language, run:
```bash
askt <ask-source> -c <out-c>
```

You can also let the compiler automatically
infer the type through file suffixes:
```bash
askt <ask-source> -o <file use standard suffix>
```

## Prerequisites

| Type | Requisites |
| ---- | ---------- |
| C compiler | C99, No extensions required |
| NASM | NASM 3.00 |
