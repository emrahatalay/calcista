# Saf C++20 hesaplama çekirdeği. Qt'ye bağımlı değildir.
add_library(calc_core STATIC
    include/calc/core/CalcError.h
    include/calc/core/Ast.h
    include/calc/core/DateCalculator.h
    include/calc/core/Decimal.h
    include/calc/core/Evaluator.h
    include/calc/core/Lexer.h
    include/calc/core/MathFunctions.h
    include/calc/core/NumberFormatter.h
    include/calc/core/Parser.h
    include/calc/core/ProgrammerEngine.h
    include/calc/core/UnitConverter.h
    src/DateCalculator.cpp
    src/Decimal.cpp
    src/Evaluator.cpp
    src/Lexer.cpp
    src/MathFunctions.cpp
    src/NumberFormatter.cpp
    src/Parser.cpp
    src/ProgrammerEngine.cpp
    src/UnitConverter.cpp
)
add_library(calc::core ALIAS calc_core)

target_include_directories(calc_core PUBLIC include)
target_compile_features(calc_core PUBLIC cxx_std_20)
calc_set_warnings(calc_core)
