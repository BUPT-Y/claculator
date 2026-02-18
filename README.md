以下是一份详细的 README 文件，涵盖了计算器的所有功能、命令、函数及使用示例。

```markdown
# Enhanced Command-Line Calculator

A powerful command-line calculator written in C++ that supports real and complex numbers, multiple bases, angle modes, variables, history, and a wide range of mathematical functions.

## Features

- **Basic arithmetic**: `+`, `-`, `*`, `/`, `^` (power), `!` (factorial)
- **Trigonometric & hyperbolic functions**: `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `sinh`, `cosh`, `tanh`, `asinh`, `acosh`, `atanh`
- **Logarithms & exponentials**: `log` (natural), `ln` (alias), `log10`, `exp`
- **Other functions**: `sqrt`, `abs`, `floor`, `ceil`, `round`, `rand()` (random number 0..1)
- **Built-in constants**: `pi`, `e`
- **Variables**: store and reuse results (`x = 2 + 3`)
- **Last result**: automatically stored in `ans` (read‑only)
- **History**: view previous inputs with `history`, replay with `!n`
- **Angle modes**: radians (`rad`) and degrees (`deg`) – affect trigonometric functions and polar input/output
- **Number bases**: output real numbers in decimal (`dec`), hexadecimal (`hex`), binary (`bin`), or octal (`oct`)
- **Complex numbers**: enable with `complex on`; input as `a+bi` or `r<θ` (polar form)
- **Complex output formats**: rectangular (`rect`) or polar (`polar`)
- **Multi‑base integer input**: `0xFF` (hex), `0b1010` (bin), `0777` (oct)
- **Random seed**: `seed <n>` to control `rand()`
- **Help & version**: `-h` and `-v` command‑line options

---

## Installation

### Requirements
- C++11 compatible compiler (g++, clang, etc.)

### Compilation
Save all source files (`*.h` and `*.cpp`) in the same directory and run:
```bash
g++ -std=c++11 -o calculator *.cpp
```

### Run
```bash
./calculator
```
To see help or version:
```bash
./calculator -h
./calculator -v
```

---

## Interactive Usage

After launching, you’ll see a prompt `>`. Type expressions or commands and press Enter. An empty line exits.

### Basic Expressions
```
> 2 + 3 * 4
= 14
> 2^3
= 8
> 5!
= 120
> sqrt(16)
= 4
> sin(pi/2)
= 1
```

### Variables
Assign values to variables (real numbers only; use `complex on` for complex):
```
> x = 10
> y = x * 2
> y
= 20
```

### Last Result (`ans`)
The result of the last successful expression is stored in `ans` (read‑only):
```
> 2+3
= 5
> ans * 2
= 10
> ans
= 10
```

### History
```
> history
1: 2+3 = 5
2: ans * 2 = 10
3: ans = 10
> !2
Replaying: ans * 2
= 10
```

### Angle Modes
- `mode` – show current mode (`rad` or `deg`)
- `mode rad` – set radians (default)
- `mode deg` – set degrees

Affects trig functions and polar input/output:
```
> mode deg
Angle mode set to degrees.
> sin(30)
= 0.5
> mode rad
Angle mode set to radians.
> sin(pi/6)
= 0.5
```

### Output Base (Real Numbers)
- `base` – show current base
- `base dec` – decimal (default)
- `base hex` – hexadecimal
- `base bin` – binary
- `base oct` – octal

Example:
```
> 255
= 255
> base hex
Output set to hexadecimal.
> 255
= 0xff
> base bin
Output set to binary.
> 255
= 0b11111111
```

### Complex Numbers
Enable complex mode, then input in rectangular `a+bi` or polar `r<θ` form.  
The angle unit for polar form follows the current angle mode (`rad` or `deg`).

- `complex` – show current status
- `complex on` – enable complex mode
- `complex off` – disable complex mode
- `format` – show current output format
- `format rect` – set rectangular output (`a+bi`) – default
- `format polar` – set polar output (`r<θ`)

Examples:
```
> complex on
Complex mode enabled.
> 1+2i
= (1,2)
> format polar
Complex output set to polar (r<theta).
> 1+2i
= 2.23607<63.4349
> 5<30                 # angle in degrees (mode is deg)
= (4.33013,2.5)
> mode rad
Angle mode set to radians.
> 1<1.0472
= (0.5,0.866025)
> i*i
= (-1,0)
> sqrt(-1)
= (0,1)
```

### Random Numbers
- `rand()` – returns a random real number between 0 and 1
- `seed <n>` – sets the random seed

```
> rand()
= 0.840188
> seed 12345
Random seed set.
> rand()
= 0.840188
```

### Multi‑base Integer Input
```
> 0xFF + 1
= 256
> 0b1010 * 2
= 20
> 0777
= 511
```

### Commands Summary
| Command             | Description                                         |
|---------------------|-----------------------------------------------------|
| `history`           | Show all previous inputs and results                |
| `!n`                | Replay history item number n                        |
| `mode`              | Show current angle mode (rad/deg)                   |
| `mode rad`          | Set angle mode to radians                           |
| `mode deg`          | Set angle mode to degrees                           |
| `base`              | Show current output base for real numbers           |
| `base dec`          | Set output base to decimal                          |
| `base hex`          | Set output base to hexadecimal                      |
| `base bin`          | Set output base to binary                           |
| `base oct`          | Set output base to octal                            |
| `complex`           | Show complex mode status                            |
| `complex on`        | Enable complex mode                                 |
| `complex off`       | Disable complex mode                                |
| `format`            | Show current complex output format (rect/polar)     |
| `format rect`       | Set complex output to rectangular (a+bi)            |
| `format polar`      | Set complex output to polar (r<θ)                   |
| `seed <n>`          | Set random seed                                     |
| `pi`                | Constant π                                          |
| `e`                 | Constant e                                          |

---

## Functions List

All functions accept real or complex arguments (except where noted).  
Trigonometric functions respect the current angle mode for real arguments.

| Function   | Description                          |
|------------|--------------------------------------|
| `sin(x)`   | Sine                                 |
| `cos(x)`   | Cosine                               |
| `tan(x)`   | Tangent                              |
| `asin(x)`  | Inverse sine (arcsine)               |
| `acos(x)`  | Inverse cosine (arccosine)           |
| `atan(x)`  | Inverse tangent (arctangent)         |
| `sinh(x)`  | Hyperbolic sine                      |
| `cosh(x)`  | Hyperbolic cosine                     |
| `tanh(x)`  | Hyperbolic tangent                    |
| `asinh(x)` | Inverse hyperbolic sine               |
| `acosh(x)` | Inverse hyperbolic cosine             |
| `atanh(x)` | Inverse hyperbolic tangent            |
| `log(x)`   | Natural logarithm                     |
| `ln(x)`    | Alias for natural logarithm           |
| `log10(x)` | Base‑10 logarithm                     |
| `sqrt(x)`  | Square root                           |
| `abs(x)`   | Absolute value (modulus for complex)  |
| `exp(x)`   | Exponential function                  |
| `floor(x)` | Largest integer ≤ x (real only)       |
| `ceil(x)`  | Smallest integer ≥ x (real only)      |
| `round(x)` | Nearest integer (real only)           |
| `rand()`   | Random real in [0,1) (real only)      |

---

## Examples

### Real Mode
```
> 3 + 4 * 2
= 11
> (3+4)*2
= 14
> 2^10
= 1024
> 7!
= 5040
> sin(30)
= 0.5
> log10(1000)
= 3
> sqrt(2)
= 1.41421
> abs(-5)
= 5
> x = 2.5
> x^2
= 6.25
> ans + 1
= 7.25
```

### Complex Mode
```
> complex on
Complex mode enabled.
> (1+2i) * (3-4i)
= (11,2)
> 5<30
= (4.33013,2.5)
> sqrt(-1)
= (0,1)
> ln(-1)
= (0,3.14159)
> sin(i)
= (0,1.1752)
> format polar
Complex output set to polar (r<theta).
> 1+2i
= 2.23607<63.4349
> ans * 2
= 4.47214<63.4349
```

### History & Replay
```
> 2+2
= 4
> 3*3
= 9
> history
1: 2+2 = 4
2: 3*3 = 9
> !1
Replaying: 2+2
= 4
```

### Output Base
```
> base hex
Output set to hexadecimal.
> 255
= 0xff
> 0b1111 + 0x10
= 0x1f
> base oct
Output set to octal.
> 64
= 0100
```

---

## Notes

- In real mode, attempting to use complex numbers or functions that return a complex result will produce an error.
- The variable `ans` is read‑only and automatically updated after each successful expression.
- Variables store only real numbers; in complex mode you cannot assign a complex number to a named variable (use `ans` for temporary storage).
- The angle mode only affects trigonometric functions when the argument is real; complex arguments are processed without conversion.
- Polar input `r<θ` always expects the angle in the current angle mode (radians or degrees).
- The `!n` command replays the exact input line; if that line contained variables whose values have changed, the new values will be used.
- Random numbers are generated using `std::rand()`; seed with `seed <n>` for reproducible sequences.

---

## License

This project is licensed under the MIT License. See the version information (`-v`) for details.

---

Enjoy calculating!
```

