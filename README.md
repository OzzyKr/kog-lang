# kog
#### by Kiral Ozan Kranda

A tree-walk interpreter written in C++20, inspired by jlox in [Crafting Interpreters](https://craftinginterpreters.com/) by Robert Nystrom.

I'm a BA4 CS student at EPFL and I wanted to know what actually happens between typing code and seeing output. So I built a language. It has closures, classes, inheritance, lexical scoping, a resolver pass, and a REPL. No external dependencies, just C++20.

## What can kog do?

```js
var greeting = "hello";
print greeting + " world";
```

### Closures

Functions capture their surrounding environment:

```js
function makeCounter() {
    var count = 0;
    function increment() {
        count = count + 1;
        print count;
    }
    return increment;
}

var counter = makeCounter();
counter(); // 1
counter(); // 2
counter(); // 3
```

### Classes & Inheritance

Just as in the popular languages like java:

```js
class Animal {
    construct(name) {
        this.name = name;
    }

    speak() {
        print this.name + " makes a sound";
    }
}

class Dog extends Animal {
    speak() {
        print this.name + " barks";
    }
}

var rex = Dog("Rex");
rex.speak(); // Rex barks
```

### Lexical Scoping

The resolver pass walks the AST before execution and binds every variable reference to the correct scope at compile time.

```js
var a = "global";
{
    function showA() {
        print a;
    }

    showA();       // global
    var a = "block";
    showA();       // still global, lexically bound
}
```

## Building

Requires a C++20 compiler and CMake 4.1+.

```bash
cmake -B build
cmake --build build
./build/kog examples/test.kog
```

Or run the REPL:

```bash
./build/kog
```
## Tests

There's a test suite in `examples/test.kog` that covers arithmetic, closures, scoping, classes, inheritance, super, constructors, bound methods, and more. Run it with:
```bash
./build/kog examples/test.kog
```
### Flags

`--dump-tokens` prints all scanned tokens before execution.

```bash
./build/kog --dump-tokens examples/test.kog
```

## How it works

The pipeline is straightforward: source code > scanner > tokens > parser > AST > resolver > interpreter.

The **scanner** tokenizes source using explicit character matching. The **parser** is a recursive descent parser that builds an AST using `std::variant`. The **resolver** does a static analysis pass to bind variables to their correct scope depth. The **interpreter** walks the AST and evaluates it.

Everything is in C++ with no external dependencies.

## Acknowledgements

This project wouldn't exist without Robert Nystrom's [Crafting Interpreters](https://craftinginterpreters.com/). If you're interested in language implementation, read that book.

## License

MIT. See [LICENSE](LICENSE).