# 🚀 EmbindCalculator

C++ калькулятор, скомпилированный в **WebAssembly** с помощью **Emscripten** и **Embind**. Выполняет высокопроизводительные вычисления прямо в браузере.

![C++](https://img.shields.io/badge/C++-17-blue)
![WebAssembly](https://img.shields.io/badge/WebAssembly-1.0-purple)
![Emscripten](https://img.shields.io/badge/Emscripten-5.0.5-orange)

## ✨ Возможности

### Базовые операции
- `add(a, b)` — сложение
- `subtract(a, b)` — вычитание
- `multiply(a, b)` — умножение
- `divide(a, b)` — деление

### Степень и корни
- `power(base, exp)` — возведение в степень
- `squareRoot(x)` — квадратный корень

### Тригонометрия
- `sin(x)` — синус (радианы)
- `cos(x)` — косинус
- `tan(x)` — тангенс

### Специальные функции
- `factorial(n)` — факториал
- `fibonacci(n)` — число Фибоначчи

### Память калькулятора
- `memoryStore(value)` — сохранить в память
- `memoryRecall()` — вызвать из памяти
- `memoryClear()` — очистить память
- `memoryAdd(value)` — добавить к памяти

### История вычислений
- `addToHistory(value)` — добавить в историю
- `getHistory()` — получить историю
- `clearHistory()` — очистить историю

## 📋 Требования

- [Emscripten](https://emscripten.org/) 3.0+
- Python 3 (для HTTP сервера)

## 🔧 Установка

### 1. Установка Emscripten

```bash
# Клонирование репозитория
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

# Установка последней версии
./emsdk install latest
./emsdk activate latest

# Активация环境 (добавить в ~/.zshrc или ~/.bashrc)
source ./emsdk_env.sh
```

### 2. Клонирование проекта

```bash
git clone <repository-url>
cd EmbindCalculator
```

## 🏗️ Сборка

```bash
# Активация Emscripten (если не в PATH)
source ~/emsdk/emsdk_env.sh

# Компиляция
./build.sh

# Или вручную:
emcc calculator.cpp -o calculator.js \
  -s WASM=1 \
  -s ALLOW_MEMORY_GROWTH=1 \
  --bind \
  -O3
```

После сборки будут созданы:
- `calculator.js` — JavaScript glue код
- `calculator.wasm` — WebAssembly модуль

## 🚀 Запуск

```bash
# Запуск HTTP сервера
python3 -m http.server 8080

# Или с использованием Node.js:
npx serve
```

Открой в браузере: `http://localhost:8080`

## 💻 Использование в JavaScript

```javascript
// Создание экземпляра калькулятора
const calc = new Module.Calculator();

// Базовые операции
console.log(calc.add(25, 17));        // 42
console.log(calc.subtract(100, 37));  // 63
console.log(calc.multiply(8, 12));    // 96
console.log(calc.divide(144, 12));    // 12

// Степень и корни
console.log(calc.power(2, 10));       // 1024
console.log(calc.squareRoot(144));    // 12

// Тригонометрия
const PI = Math.PI;
console.log(calc.sin(PI / 2));        // ~1
console.log(calc.cos(0));             // 1
console.log(calc.tan(PI / 4));        // ~1

// Специальные функции
console.log(calc.factorial(5));       // 120
console.log(calc.fibonacci(15));      // 610

// Работа с памятью
calc.memoryStore(42.5);
calc.memoryAdd(7.5);
console.log(calc.memoryRecall());     // 50

// История
calc.addToHistory(100);
calc.addToHistory(200);
console.log(calc.getHistory());

// Освобождение памяти
calc.delete();
```

## 📁 Структура проекта

```
EmbindCalculator/
├── calculator.cpp   — исходный C++ код
├── calculator.js    — сгенерированный JavaScript glue
├── calculator.wasm  — скомпилированный WebAssembly
├── index.html       — веб-интерфейс
├── build.sh         — скрипт сборки
└── README.md        — этот файл
```

## 🔍 API Reference

### `Calculator`

Класс калькулятора с методами для математических операций.

#### Методы

| Метод | Параметры | Возврат | Описание |
|-------|-----------|---------|----------|
| `add(a, b)` | `int a, int b` | `int` | Сложение двух чисел |
| `subtract(a, b)` | `int a, int b` | `int` | Вычитание |
| `multiply(a, b)` | `int a, int b` | `int` | Умножение |
| `divide(a, b)` | `double a, double b` | `double` | Деление (возвращает `NaN` при делении на 0) |
| `power(base, exp)` | `double base, double exp` | `double` | Возведение в степень |
| `squareRoot(x)` | `double x` | `double` | Квадратный корень (возвращает `NaN` для отрицательных) |
| `sin(x)` | `double x` | `double` | Синус (радианы) |
| `cos(x)` | `double x` | `double` | Косинус |
| `tan(x)` | `double x` | `double` | Тангенс |
| `factorial(n)` | `int n` | `int` | Факториал (-1 для отрицательных) |
| `fibonacci(n)` | `int n` | `int` | n-е число Фибоначчи |
| `memoryStore(value)` | `double value` | `void` | Сохранить значение в память |
| `memoryRecall()` | — | `double` | Получить значение из памяти |
| `memoryClear()` | — | `void` | Очистить память |
| `memoryAdd(value)` | `double value` | `double` | Добавить к памяти |
| `addToHistory(value)` | `double value` | `void` | Добавить в историю |
| `getHistory()` | — | `string` | Получить историю |
| `clearHistory()` | — | `void` | Очистить историю |
| `greet(name)` | `string name` | `string` | Приветствие |
| `getInfo()` | — | `string` | Информация о калькуляторе |

## 🎨 Примеры

### Использование с промисами

```javascript
Module.onRuntimeInitialized = () => {
    const calc = new Module.Calculator();
    // ... ваш код
};
```

### Обработка ошибок

```javascript
const result = calc.divide(10, 0);
if (isNaN(result)) {
    console.log("Ошибка: деление на ноль");
}
```

## 🛠️ Разработка

### Добавление новых функций

1. Добавьте метод в `calculator.cpp`:

```cpp
double myFunction(double x) const {
    return x * 2;
}
```

2. Экспортируйте в `EMSCRIPTEN_BINDINGS`:

```cpp
.function("myFunction", &Calculator::myFunction)
```

3. Пересоберите:

```bash
./build.sh
```

## 📄 Лицензия

MIT License

## 🤝 Вклад

Pull requests приветствуются!

## 📚 Полезные ссылки

- [Emscripten Documentation](https://emscripten.org/docs/introducing_emscripten/about.html)
- [Embind Tutorial](https://emscripten.org/docs/porting/guidelines/function_pointer_issues.html#embind)
- [WebAssembly Specification](https://webassembly.github.io/spec/)

---

Создано с ❤️ используя C++, Emscripten и WebAssembly
