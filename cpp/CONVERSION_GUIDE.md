# Converting Nature of Code Processing sketches to C++

Every runnable example in this book lives as Processing (`.pde`) source under
`noc_html/processingjs/chapterNN/<example_dir>/`. This `cpp/` tree is a 1:1
port of those examples to standalone C++17 built on SFML, using the
Processing-compatible shim in `cpp/include/noc/`.

## Layout

```
cpp/
  include/noc/
    PVector.h    -- port of Processing's PVector class
    Compat.h     -- free functions: random(), map(), constrain(), noise(), PI, ...
    Sketch.h     -- base class emulating size()/background()/fill()/ellipse()/... via SFML
  chapterNN/<example_dir>/
    main.cpp     -- the sketch: subclasses Sketch, overrides setup()/draw()
    Foo.h        -- any supporting class from the original Foo.pde (header-only)
  CMakeLists.txt -- globs chapter*/intro subdirectories, builds one executable per example
```

Each `<example_dir>` becomes an executable named `chapterNN_<example_dir>`.

## Conversion pattern

Given an original example folder with `main.pde` (setup/draw) and zero or more
class files like `Mover.pde`, `Particle.pde`:

1. **The sketch itself** becomes `main.cpp`:
   ```cpp
   #include "noc/Sketch.h"
   #include "Mover.h"   // if there are supporting classes

   class MySketch : public Sketch {
   public:
       Mover mover{*this};   // or pointer, if it needs multi-arg construction

       void setup() override {
           size(800, 200);
           smooth();
       }

       void draw() override {
           background(255);
           mover.update();
           mover.display();
       }
   };

   int main() {
       MySketch sketch;
       sketch.run(800, 200, "Example description");
       return 0;
   }
   ```

2. **Each supporting class** (`Mover.pde` -> `Mover.h`) is ported as a
   header-only class. Since the original class's methods call Processing's
   global draw functions (`ellipse()`, `fill()`, ...), give the class a
   reference to the owning `Sketch` (conventionally named `p`, mirroring
   Processing's implicit `PApplet` context) and route draw/`width`/`height`
   calls through it:
   ```cpp
   #pragma once
   #include "noc/PVector.h"
   #include "noc/Sketch.h"

   class Mover {
   public:
       PVector location, velocity, acceleration;

       explicit Mover(Sketch& p) : p(p) {
           location = PVector(p.width / 2, p.height / 2);
       }

       void display() {
           p.fill(127);
           p.ellipse(location.x, location.y, 48, 48);
       }

   private:
       Sketch& p;
   };
   ```
   If a class doesn't draw anything and doesn't need width/height (e.g. a
   plain data class like `DNA` in the genetic algorithms chapter), it does
   not need a `Sketch&` member at all.

3. **Type mapping**
   | Processing / Java         | C++                                   |
   |----------------------------|----------------------------------------|
   | `PVector`                  | `PVector` (from `noc/PVector.h`)       |
   | `ArrayList<Foo>`            | `std::vector<Foo>`                    |
   | `Foo[] arr = new Foo[n]`    | `std::vector<Foo> arr(n)`              |
   | `String`                   | `std::string`                          |
   | `color`                    | keep as 3-4 `float` r,g,b,(a) params, or `sf::Color` if stored |
   | `void setup()/draw()`      | `override` on `Sketch`                |
   | `random(a,b)`, `map(...)`, `constrain(...)`, `dist(...)`, `lerp(...)`, `radians(...)` | free functions in `noc/Compat.h`, already in global namespace |
   | `noise(x,y)`               | `p.noise(x, y)` (member of `Sketch`)  |
   | iterator `while (it.hasNext())` removal-during-iteration patterns | use `std::vector::erase` with an index loop or `std::remove_if` |

4. **Global functions used inside a class method** (`ellipse()`, `fill()`,
   `random()`, `width`, `height`, etc.) become `p.ellipse()`, `p.fill()`,
   `p.width`, `p.height`, etc. `random()`/`constrain()`/`map()`/`dist()`/
   `radians()`/`lerp()` are plain free functions (no `p.` needed) since
   they're declared at global scope in `Compat.h`. `noise()` needs `p.`
   because it carries internal Perlin state per-sketch.

5. Keep the original comments, variable names, and example numbering
   (`// Example 1-8: ...`) so the C++ version stays traceable to the
   Processing original and to the book text in `chapters/*/index.html`.

6. Multiple `.pde` sketches that only differ slightly (e.g. an "acceleration"
   example and its "with array of movers" variant) are still ported as
   fully separate example directories, exactly mirroring the
   `noc_html/processingjs` structure — do not merge or de-duplicate them.

## What's NOT implemented in the shim

- `loadImage()` / `PImage` / `get()`/`set()` pixel access: not backed by
  SFML in `Sketch.h`. The handful of examples using this (e.g. flow field
  visualizations from an image, GOL patterns loaded from a file) need a
  small case-by-case addition — either load via `sf::Image` directly in
  that example's `main.cpp`, or skip the image-loading feature and seed
  data randomly, noting this in a comment.
- `saveFrame()`: omit (no output-frame capture in this port).
- Real Java-style `ArrayList` iterator removal: use
  `vec.erase(vec.begin() + i)` inside a reverse index loop, matching the
  original's intent of "remove finished items during update".

## Build & verify

```
cd cpp && mkdir -p build && cd build
cmake .. && make -j$(nproc)
```

Every example directory with a `main.cpp` becomes its own target. Build
errors should be fixed directly in that example's files. To smoke-test that
a binary runs without crashing (headless CI/container):

```
xvfb-run -a timeout 3 ./chapterNN_example_dir; echo $?
```
Exit code `124` (timeout) is expected and means it ran fine as an
open-ended render loop; a crash or nonzero-non-124 exit means something's
wrong.
