# Line Equations - Windows and Linux

Line Equations is an 8th/9th grade (US) algebra topic. This console program helps demonstrate different equation types and visualize equations graphically.

Rewritten in C for portability (originated as a web app), with C++ only used as requiredfor Microsoft Unit tests. On Windows, it displays using Unicode quarter blocks; on Linux, it uses a plain-text plot.

Enter a reference point as `(x, y)` to plot it by itself. Fractional coordinates are supported; the plain-text plot rounds them to the nearest grid cell.

## Build on Linux x64

With GCC or Clang and GNU Make installed, run:

```sh
make linux-x64
```

The executable is written to `build/linux-x64/LineEquations`.

See also

* [blog entry](https://techwithdave.davevw.com/2026/12/parsing-and-plotting-algebraic-line.html)
* [lineq-webapp](https://github.com/davervw/lineq-webapp)
* [lineq-arduino](https://github.com/davervw/lineq-arduino)
* [lineq-c64](https://github.com/davervw/lineq-c64)

![screenshot](media/screenshot.png)

![screenshot-linux](media/screenshot-linux.png)
