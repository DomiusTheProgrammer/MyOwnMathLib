#include <cstdlib>
#include <functional>
#include <ios>
#include <iostream>
#include <limits>
#include <math>
#include <physic>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

using std::print, std::println;

// ---------------------------------------------------------------------------
// Operators
// ---------------------------------------------------------------------------

enum class Operator {
  // arithmetic
  ADD,
  SUBTRACT,
  MULTIPLY,
  DIVIDE,
  MODULO,
  AVERAGE,
  // powers
  SQUARE,
  CUBIC,
  POW,
  ROOT,
  // number theory
  FAKULT,
  // conditions
  INTEGER,
  POSITIVE,
  NEGATIVE,
  ZERO,
  // statistics
  MIN,
  MAX,
  // physics (speed, distance, time)
  VELOCITY,
  DISTANCE,
  TIME,
  ACCELERATION,
  AVERAGE_VELOCITY,
  FINAL_VELOCITY,
  // control
  HELP,
  EXIT,
  QUIT,
  UNKNOWN

};

Operator stringToOperator(const std::string &operation) {
  static const std::unordered_map<std::string, Operator> table = {
      {"-add", Operator::ADD},
      {"-subtract", Operator::SUBTRACT},
      {"-multiply", Operator::MULTIPLY},
      {"-divide", Operator::DIVIDE},
      {"-modulo", Operator::MODULO},
      {"-average", Operator::AVERAGE},
      {"-square", Operator::SQUARE},
      {"-cubic", Operator::CUBIC},
      {"-pow", Operator::POW},
      {"-root", Operator::ROOT},
      {"-fakult", Operator::FAKULT},
      {"-integer", Operator::INTEGER},
      {"-positive", Operator::POSITIVE},
      {"-negative", Operator::NEGATIVE},
      {"-zero", Operator::ZERO},
      {"-min", Operator::MIN},
      {"-max", Operator::MAX},
      {"-help", Operator::HELP},
      {"-exit", Operator::EXIT},
      {"-quit", Operator::QUIT},
      {"-velocity", Operator::VELOCITY},
      {"-distance", Operator::DISTANCE},
      {"-time", Operator::TIME},
      {"-acceleration", Operator::ACCELERATION},
      {"-average-velocity", Operator::AVERAGE_VELOCITY},
      {"-final-velocity", Operator::FINAL_VELOCITY}};
  auto it = table.find(operation);
  return it != table.end() ? it->second : Operator::UNKNOWN;
}

// ---------------------------------------------------------------------------
// Input / output helpers
// ---------------------------------------------------------------------------

void printWelcomeMessage() {
  println("Hello, User!");
  println("Welcome to the Math Program!");
  println("------------------------------------------------------------");
}

void printHelp() {
  println("Available operations:");
  println("-add, -subtract, -multiply, -divide, -modulo, -average");
  println("-square, -cubic, -pow, -root");
  println("-fakult");
  println("-integer, -positive, -negative, -zero");
  println("-min, -max");
  println("-velocity, -distance, -time");
  println("-acceleration, -average-velocity, -final-velocity");
  println("Type '-exit' or '-quit' to leave the program.");
}

double readNumber(const std::string &prompt) {
  double number;
  print("{}", prompt);
  std::cin >> number;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  return number;
}

// ---------------------------------------------------------------------------
// Calculation helpers
// ---------------------------------------------------------------------------

void calculateUnary(const std::function<double(double)> &func) {
  double a = readNumber("Enter the number: ");
  println("{}", func(a));
}

void calculateBinary(const std::function<double(double, double)> &func) {
  double a = readNumber("Enter the first number: ");
  double b = readNumber("Enter the second number: ");
  println("{}", func(a, b));
}
void calculatePhysicsBinary(const std::function<void(double, double)> &func) {
  double a = readNumber("Enter the first number: ");
  double b = readNumber("Enter the second number: ");
  func(a, b);
}

void calculatePhysicsTernary(
    const std::function<void(double, double, double)> &func) {
  double a = readNumber("Enter the initial velocity: ");
  double b = readNumber("Enter the start position: ");
  double c = readNumber("Enter the time: ");
  func(a, b, c);
}

// min / max over a list of numbers
void calculateList(
    const std::function<double(const std::vector<double> &)> &func) {
  std::vector<double> values;
  int n = static_cast<int>(readNumber("Enter the number of values: "));
  for (int i = 0; i < n; ++i) {
    values.push_back(readNumber("Enter value: "));
  }
  println("{}", func(values));
}

// predicates return "true" / "false" as string
void calculateBool(const std::function<bool(double)> &func) {
  double a = readNumber("Enter the number: ");
  println("{}", func(a));
}

// ---------------------------------------------------------------------------
// Dispatch
// ---------------------------------------------------------------------------

// Returns false when the program should exit.
bool handleOperation(Operator op) {
  switch (op) {
  // arithmetic
  case Operator::ADD:
    calculateBinary(math::arithmetic::add);
    break;
  case Operator::SUBTRACT:
    calculateBinary(math::arithmetic::subtract);
    break;
  case Operator::MULTIPLY:
    calculateBinary(math::arithmetic::multiply);
    break;
  case Operator::DIVIDE:
    calculateBinary(math::arithmetic::divide);
    break;
  case Operator::MODULO:
    calculateBinary([](double a, double b) {
      return math::arithmetic::modulo(static_cast<int>(a), static_cast<int>(b));
    });
    break;
  case Operator::AVERAGE:
    calculateBinary(math::statistics::average);
    break;

  // powers
  case Operator::SQUARE:
    calculateUnary(math::power::square);
    break;
  case Operator::CUBIC:
    calculateUnary(math::power::cubic);
    break;
  case Operator::POW:
    calculateBinary(math::power::pow);
    break;
  case Operator::ROOT:
    calculateUnary(math::power::squareRoot);
    break;

  // number theory
  case Operator::FAKULT:
    calculateUnary([](double a) {
      return static_cast<double>(math::number_theory::factorial(a));
    });
    break;

  // conditions
  case Operator::INTEGER:
    calculateBool(math::conditions::isInteger);
    break;
  case Operator::POSITIVE:
    calculateBool(math::conditions::isPositive);
    break;
  case Operator::NEGATIVE:
    calculateBool(math::conditions::isNegative);
    break;
  case Operator::ZERO:
    calculateBool(math::conditions::isZero);
    break;

  // statistics
  case Operator::MIN:
    calculateList(math::statistics::min);
    break;
  case Operator::MAX:
    calculateList(math::statistics::max);
    break;

  // physics (speed, distance, time)
  case Operator::VELOCITY:
    calculatePhysicsTernary(physic::cinematic::calculateVelocity);
    break;
  case Operator::DISTANCE:
    calculatePhysicsBinary(physic::cinematic::calculateDistance);
    break;
  case Operator::TIME:
    calculatePhysicsBinary(physic::cinematic::calculateTime);
    break;
  case Operator::ACCELERATION:
    calculatePhysicsTernary(physic::cinematic::calculateAcceleration);
    break;
  case Operator::AVERAGE_VELOCITY:
    calculatePhysicsBinary(physic::cinematic::calculateAverageVelocity);
    break;
  case Operator::FINAL_VELOCITY:
    calculatePhysicsTernary(physic::cinematic::calculateFinalVelocity);
    break;
  // control
  case Operator::HELP:
    printHelp();
    break;
  case Operator::EXIT:
  case Operator::QUIT:
    return false;
  case Operator::UNKNOWN:
    println("Unknown operation! Use '-help' for help.");
    printHelp();
    break;
  }
  return true;
}

int main() {
  printWelcomeMessage();
  bool running = true;
  while (running) {
    println("Which operation would you like to perform? Write it down (-help "
            "for help): ");
    std::string operation;
    std::getline(std::cin, operation);
    if (operation.empty()) {
      println("No input provided! Use '-help' for help.");
      continue;
    }
    // Errors such as division by zero are thrown as exceptions
    try {
      running = handleOperation(stringToOperator(operation));
    } catch (const std::exception &e) {
      std::cout << "An error occurred: " << e.what() << '\n';
    }
  }
  return EXIT_SUCCESS;
}
