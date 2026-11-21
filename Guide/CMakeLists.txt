include(cmake/Examples.cmake)

# Reference files contain comments only; examples each have their own executable.
file(GLOB_RECURSE guide_reference_sources CONFIGURE_DEPENDS
    "*Reference.cpp" "*Overview.cpp" "*Architecture.cpp")
add_library(guide_reference OBJECT 00-Index.cpp 00-Comparison-Tables.cpp ${guide_reference_sources})

guide_example(guide_basic_01_Hello_World 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/01-Hello-World.cpp")
guide_test(guide_basic_01_Hello_World)

guide_example(guide_basic_02_Variables 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/02-Variables.cpp")
guide_test(guide_basic_02_Variables)

guide_example(guide_basic_03_Data_Types 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/03-Data-Types.cpp")
guide_test(guide_basic_03_Data_Types)

guide_example(guide_basic_04_Arithmetic 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/04-Arithmetic.cpp")
guide_test(guide_basic_04_Arithmetic)

guide_example(guide_basic_05_Comparisons 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/05-Comparisons.cpp")
guide_test(guide_basic_05_Comparisons)

guide_example(guide_basic_06_Console_Input 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/06-Console-Input.cpp")
guide_test(guide_basic_06_Console_Input)

guide_example(guide_basic_07_Conditions 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/07-Conditions.cpp")
guide_test(guide_basic_07_Conditions)

guide_example(guide_basic_08_Logical_Operators 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/08-Logical-Operators.cpp")
guide_test(guide_basic_08_Logical_Operators)

guide_example(guide_basic_09_While_Loops 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/09-While-Loops.cpp")
guide_test(guide_basic_09_While_Loops)

guide_example(guide_basic_10_For_Loops 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/10-For-Loops.cpp")
guide_test(guide_basic_10_For_Loops)

guide_example(guide_basic_11_Pointers 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/11-Pointers.cpp")
guide_test(guide_basic_11_Pointers)

guide_example(guide_basic_12_Function_Structure 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/12-Function-Structure.cpp")
guide_test(guide_basic_12_Function_Structure)

guide_example(guide_basic_13_Void_Functions 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/13-Void-Functions.cpp")
guide_test(guide_basic_13_Void_Functions)

guide_example(guide_basic_14_Return_Values 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/14-Return-Values.cpp")
guide_test(guide_basic_14_Return_Values)

guide_example(guide_basic_15_Parameters 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/15-Parameters.cpp")
guide_test(guide_basic_15_Parameters)

guide_example(guide_basic_16_Overloads 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/16-Overloads.cpp")
guide_test(guide_basic_16_Overloads)

guide_example(guide_basic_17_Scope 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/17-Scope.cpp")
guide_test(guide_basic_17_Scope)

guide_example(guide_basic_18_Value_Reference_Pointer 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/18-Value-Reference-Pointer.cpp")
guide_test(guide_basic_18_Value_Reference_Pointer)

guide_example(guide_basic_19_Const_Parameters 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/19-Const-Parameters.cpp")
guide_test(guide_basic_19_Const_Parameters)

guide_example(guide_basic_20_Recursion 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/20-Recursion.cpp")
guide_test(guide_basic_20_Recursion)

guide_example(guide_basic_21_Function_Templates 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/21-Function-Templates.cpp")
guide_test(guide_basic_21_Function_Templates)

guide_example(guide_basic_22_Inline_and_Lambdas 20 "1-Basic-C-and-CPP-Functionality/00-Language-Basics/22-Inline-and-Lambdas.cpp")
guide_test(guide_basic_22_Inline_and_Lambdas)

guide_foundation(1_01_01 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.01-std-cout/Example.cpp")
guide_test(guide_1_01_01)

guide_foundation(1_01_02 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.02-std-cerr/Example.cpp")
guide_test(guide_1_01_02)

guide_foundation(1_01_03 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.03-std-printf/Example.cpp")
guide_test(guide_1_01_03)

guide_foundation(1_01_04 23 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.04-std-print/Example.cpp")
guide_test(guide_1_01_04)

guide_foundation(1_01_05 23 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.05-std-println/Example.cpp")
guide_test(guide_1_01_05)

guide_foundation(1_01_06 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.06-std-cin/Example.cpp")
guide_fixture(guide_1_01_06 stdin.txt [==[ q
]==])
guide_test(guide_1_01_06 INPUT stdin.txt)

guide_foundation(1_01_07 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.07-std-getline/Example.cpp")
guide_fixture(guide_1_01_07 stdin.txt [==[one record with spaces
]==])
guide_test(guide_1_01_07 INPUT stdin.txt)

guide_foundation(1_01_08 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.08-std-scanf/Example.cpp")
guide_fixture(guide_1_01_08 stdin.txt [==[READY
]==])
guide_test(guide_1_01_08 INPUT stdin.txt)

guide_foundation(1_01_09 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.09-std-fgets/Example.cpp")
guide_fixture(guide_1_01_09 stdin.txt [==[ping
]==])
guide_test(guide_1_01_09 INPUT stdin.txt)

guide_foundation(1_01_10 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.10-std-ifstream/Example.cpp")
guide_fixture(guide_1_01_10 input.txt [==[jobs=4
]==])
guide_test(guide_1_01_10 ARGS "input.txt")

guide_foundation(1_01_11 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.11-std-ofstream/Example.cpp")
guide_test(guide_1_01_11 ARGS "output.txt")

guide_foundation(1_01_12 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.12-std-fstream/Example.cpp")
guide_test(guide_1_01_12 ARGS "rw.bin")

guide_foundation(1_01_13 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.13-std-FILE/Example.cpp")
guide_test(guide_1_01_13 ARGS "scratch.txt")

guide_foundation(1_01_14 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.14-std-fopen/Example.cpp")
guide_fixture(guide_1_01_14 magic.bin [==[Q]==])
guide_test(guide_1_01_14 ARGS "magic.bin")

guide_foundation(1_01_15 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.15-std-fread/Example.cpp")
guide_fixture(guide_1_01_15 header.bin [==[LOG1]==])
guide_test(guide_1_01_15 ARGS "header.bin")

guide_foundation(1_01_16 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.16-std-fwrite/Example.cpp")
guide_test(guide_1_01_16 ARGS "record.bin")

guide_foundation(1_01_17 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.17-std-fseek/Example.cpp")
guide_fixture(guide_1_01_17 record.bin [==[AB]==])
guide_test(guide_1_01_17 ARGS "record.bin")

guide_foundation(1_01_18 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.18-std-ftell/Example.cpp")
guide_fixture(guide_1_01_18 record.bin [==[AB]==])
guide_test(guide_1_01_18 ARGS "record.bin")

guide_foundation(1_01_19 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.19-std-fclose/Example.cpp")
guide_test(guide_1_01_19 ARGS "commit.txt")

guide_foundation(1_01_20 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.20-std-ferror/Example.cpp")
guide_fixture(guide_1_01_20 payload.bin [==[abc]==])
guide_test(guide_1_01_20 ARGS "payload.bin")

guide_foundation(1_01_21 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.21-std-fflush/Example.cpp")
guide_test(guide_1_01_21)

guide_foundation(1_01_22 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.22-std-format/Example.cpp")
guide_test(guide_1_01_22)

guide_foundation(1_01_23 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.23-std-snprintf/Example.cpp")
guide_test(guide_1_01_23)

guide_foundation(1_01_24 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.24-std-to-chars/Example.cpp")
guide_test(guide_1_01_24)

guide_foundation(1_01_25 20 "1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.25-std-from-chars/Example.cpp")
guide_test(guide_1_01_25)

guide_foundation(1_02_01 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.01-std-unique-ptr/Example.cpp")
guide_test(guide_1_02_01 ARGS "scratch.txt")

guide_foundation(1_02_02 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.02-std-shared-ptr/Example.cpp")
guide_test(guide_1_02_02)

guide_foundation(1_02_03 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.03-std-weak-ptr/Example.cpp")
guide_test(guide_1_02_03)

guide_foundation(1_02_04 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.04-std-make-unique/Example.cpp")
guide_test(guide_1_02_04)

guide_foundation(1_02_05 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.05-std-make-shared/Example.cpp")
guide_test(guide_1_02_05)

guide_foundation(1_02_06 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.06-std-malloc/Example.cpp")
guide_test(guide_1_02_06)

guide_foundation(1_02_07 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.07-std-calloc/Example.cpp")
guide_test(guide_1_02_07)

guide_foundation(1_02_08 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.08-std-realloc/Example.cpp")
guide_test(guide_1_02_08)

guide_foundation(1_02_09 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.09-std-free/Example.cpp")
guide_test(guide_1_02_09)

guide_foundation(1_02_10 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.10-new/Example.cpp")
guide_test(guide_1_02_10)

guide_foundation(1_02_11 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.11-delete/Example.cpp")
guide_test(guide_1_02_11)

guide_foundation(1_02_12 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.12-std-construct-at/Example.cpp")
guide_test(guide_1_02_12)

guide_foundation(1_02_13 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.13-std-destroy-at/Example.cpp")
guide_test(guide_1_02_13)

guide_foundation(1_02_14 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.14-std-align/Example.cpp")
guide_test(guide_1_02_14)

guide_foundation(1_02_15 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.15-std-memcpy/Example.cpp")
guide_test(guide_1_02_15)

guide_foundation(1_02_16 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.16-std-memmove/Example.cpp")
guide_test(guide_1_02_16)

guide_foundation(1_02_17 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.17-std-memset/Example.cpp")
guide_test(guide_1_02_17)

guide_foundation(1_02_18 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.18-std-bit-cast/Example.cpp")
guide_test(guide_1_02_18)

guide_foundation(1_02_19 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.19-std-allocator/Example.cpp")
guide_test(guide_1_02_19)

guide_foundation(1_02_20 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.20-std-pmr-memory-resource/Example.cpp")
guide_test(guide_1_02_20)

guide_foundation(1_02_21 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.21-std-pmr-polymorphic-allocator/Example.cpp")
guide_test(guide_1_02_21)

guide_foundation(1_02_22 20 "1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.22-std-pmr-monotonic-buffer-resource/Example.cpp")
guide_test(guide_1_02_22)

guide_foundation(1_03_01 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.01-std-array/Example.cpp")
guide_test(guide_1_03_01)

guide_foundation(1_03_02 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.02-std-vector/Example.cpp")
guide_test(guide_1_03_02)

guide_foundation(1_03_03 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.03-std-deque/Example.cpp")
guide_test(guide_1_03_03)

guide_foundation(1_03_04 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.04-std-list/Example.cpp")
guide_test(guide_1_03_04)

guide_foundation(1_03_05 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.05-std-map/Example.cpp")
guide_test(guide_1_03_05)

guide_foundation(1_03_06 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.06-std-set/Example.cpp")
guide_test(guide_1_03_06)

guide_foundation(1_03_07 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.07-std-unordered-map/Example.cpp")
guide_test(guide_1_03_07)

guide_foundation(1_03_08 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.08-std-unordered-set/Example.cpp")
guide_test(guide_1_03_08)

guide_foundation(1_03_09 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.09-std-stack/Example.cpp")
guide_test(guide_1_03_09)

guide_foundation(1_03_10 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.10-std-queue/Example.cpp")
guide_test(guide_1_03_10)

guide_foundation(1_03_11 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.11-std-priority-queue/Example.cpp")
guide_test(guide_1_03_11)

guide_foundation(1_03_12 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.12-std-string/Example.cpp")
guide_test(guide_1_03_12)

guide_foundation(1_03_13 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.13-std-string-view/Example.cpp")
guide_test(guide_1_03_13)

guide_foundation(1_03_14 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.14-std-span/Example.cpp")
guide_test(guide_1_03_14)

guide_foundation(1_03_15 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.15-std-pair/Example.cpp")
guide_test(guide_1_03_15)

guide_foundation(1_03_16 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.16-std-tuple/Example.cpp")
guide_test(guide_1_03_16)

guide_foundation(1_03_17 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.17-std-get/Example.cpp")
guide_test(guide_1_03_17)

guide_foundation(1_03_18 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.18-std-optional/Example.cpp")
guide_test(guide_1_03_18)

guide_foundation(1_03_19 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.19-std-variant/Example.cpp")
guide_test(guide_1_03_19)

guide_foundation(1_03_20 20 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.20-std-visit/Example.cpp")
guide_test(guide_1_03_20)

guide_foundation(1_03_21 23 "1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.21-std-expected/Example.cpp")
guide_test(guide_1_03_21)

guide_foundation(1_04_01 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.01-std-begin/Example.cpp")
guide_test(guide_1_04_01)

guide_foundation(1_04_02 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.02-std-end/Example.cpp")
guide_test(guide_1_04_02)

guide_foundation(1_04_03 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.03-std-distance/Example.cpp")
guide_test(guide_1_04_03)

guide_foundation(1_04_04 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.04-std-advance/Example.cpp")
guide_test(guide_1_04_04)

guide_foundation(1_04_05 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.05-std-back-inserter/Example.cpp")
guide_test(guide_1_04_05)

guide_foundation(1_04_06 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.06-std-sort/Example.cpp")
guide_test(guide_1_04_06)

guide_foundation(1_04_07 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.07-std-ranges-sort/Example.cpp")
guide_test(guide_1_04_07)

guide_foundation(1_04_08 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.08-std-ranges-find-if/Example.cpp")
guide_test(guide_1_04_08)

guide_foundation(1_04_09 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.09-std-ranges-lower-bound/Example.cpp")
guide_test(guide_1_04_09)

guide_foundation(1_04_10 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.10-std-ranges-transform/Example.cpp")
guide_test(guide_1_04_10)

guide_foundation(1_04_11 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.11-std-erase-if/Example.cpp")
guide_test(guide_1_04_11)

guide_foundation(1_04_12 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.12-std-accumulate/Example.cpp")
guide_test(guide_1_04_12)

guide_foundation(1_04_13 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.13-std-reduce/Example.cpp")
guide_test(guide_1_04_13)

guide_foundation(1_04_14 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.14-std-transform-reduce/Example.cpp")
guide_test(guide_1_04_14)

guide_foundation(1_04_15 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.15-std-exclusive-scan/Example.cpp")
guide_test(guide_1_04_15)

guide_foundation(1_04_16 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.16-std-views-iota/Example.cpp")
guide_test(guide_1_04_16)

guide_foundation(1_04_17 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.17-std-views-filter/Example.cpp")
guide_test(guide_1_04_17)

guide_foundation(1_04_18 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.18-std-views-transform/Example.cpp")
guide_test(guide_1_04_18)

guide_foundation(1_04_19 20 "1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.19-std-views-take/Example.cpp")
guide_test(guide_1_04_19)

guide_foundation(1_05_01 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.01-Function-templates/Example.cpp")
guide_test(guide_1_05_01)

guide_foundation(1_05_02 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.02-Class-templates/Example.cpp")
guide_test(guide_1_05_02)

guide_foundation(1_05_03 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.03-Variadic-templates-and-fold-expressions/Example.cpp")
guide_test(guide_1_05_03)

guide_foundation(1_05_04 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.04-Template-specialization-and-deduction/Example.cpp")
guide_test(guide_1_05_04)

guide_foundation(1_05_05 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.05-requires/Example.cpp")
guide_test(guide_1_05_05)

guide_foundation(1_05_06 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.06-std-same-as/Example.cpp")
guide_test(guide_1_05_06)

guide_foundation(1_05_07 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.07-std-integral/Example.cpp")
guide_test(guide_1_05_07)

guide_foundation(1_05_08 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.08-std-remove-cvref-t/Example.cpp")
guide_test(guide_1_05_08)

guide_foundation(1_05_09 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.09-std-is-trivially-copyable-v/Example.cpp")
guide_test(guide_1_05_09)

guide_foundation(1_05_10 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.10-std-move/Example.cpp")
guide_test(guide_1_05_10)

guide_foundation(1_05_11 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.11-std-forward/Example.cpp")
guide_test(guide_1_05_11)

guide_foundation(1_05_12 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.12-std-invoke/Example.cpp")
guide_test(guide_1_05_12)

guide_foundation(1_05_13 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.13-std-function/Example.cpp")
guide_test(guide_1_05_13)

guide_foundation(1_05_14 23 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.14-std-move-only-function/Example.cpp")
guide_test(guide_1_05_14)

guide_foundation(1_05_15 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.15-constexpr/Example.cpp")
guide_test(guide_1_05_15)

guide_foundation(1_05_16 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.16-consteval/Example.cpp")
guide_test(guide_1_05_16)

guide_foundation(1_05_17 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.17-constinit/Example.cpp")
guide_test(guide_1_05_17)

guide_foundation(1_05_18 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.18-if-constexpr/Example.cpp")
guide_test(guide_1_05_18)

guide_foundation(1_05_19 20 "1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.19-static-assert/Example.cpp")
guide_test(guide_1_05_19)

guide_foundation(1_06_01 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.01-std-thread/Example.cpp")
guide_test(guide_1_06_01)

guide_foundation(1_06_02 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.02-std-jthread/Example.cpp")
guide_test(guide_1_06_02)

guide_foundation(1_06_03 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.03-std-stop-source/Example.cpp")
guide_test(guide_1_06_03)

guide_foundation(1_06_04 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.04-std-stop-token/Example.cpp")
guide_test(guide_1_06_04)

guide_foundation(1_06_05 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.05-std-stop-callback/Example.cpp")
guide_test(guide_1_06_05)

guide_foundation(1_06_06 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.06-std-mutex/Example.cpp")
guide_test(guide_1_06_06)

guide_foundation(1_06_07 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.07-std-lock-guard/Example.cpp")
guide_test(guide_1_06_07)

guide_foundation(1_06_08 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.08-std-unique-lock/Example.cpp")
guide_test(guide_1_06_08)

guide_foundation(1_06_09 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.09-std-scoped-lock/Example.cpp")
guide_test(guide_1_06_09)

guide_foundation(1_06_10 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.10-std-shared-mutex/Example.cpp")
guide_test(guide_1_06_10)

guide_foundation(1_06_11 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.11-std-shared-lock/Example.cpp")
guide_test(guide_1_06_11)

guide_foundation(1_06_12 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.12-std-condition-variable/Example.cpp")
guide_test(guide_1_06_12)

guide_foundation(1_06_13 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.13-std-condition-variable-any/Example.cpp")
guide_test(guide_1_06_13)

guide_foundation(1_06_14 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.14-std-counting-semaphore/Example.cpp")
guide_test(guide_1_06_14)

guide_foundation(1_06_15 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.15-std-latch/Example.cpp")
guide_test(guide_1_06_15)

guide_foundation(1_06_16 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.16-std-barrier/Example.cpp")
guide_test(guide_1_06_16)

guide_foundation(1_06_17 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.17-std-atomic/Example.cpp")
guide_test(guide_1_06_17)

guide_foundation(1_06_18 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.18-std-atomic-ref/Example.cpp")
guide_test(guide_1_06_18)

guide_foundation(1_06_19 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.19-std-memory-order/Example.cpp")
guide_test(guide_1_06_19)

guide_foundation(1_06_20 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.20-std-async/Example.cpp")
guide_test(guide_1_06_20)

guide_foundation(1_06_21 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.21-std-future/Example.cpp")
guide_test(guide_1_06_21)

guide_foundation(1_06_22 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.22-std-promise/Example.cpp")
guide_test(guide_1_06_22)

guide_foundation(1_06_23 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.23-std-packaged-task/Example.cpp")
guide_test(guide_1_06_23)

guide_foundation(1_06_24 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.24-std-chrono-steady-clock/Example.cpp")
guide_test(guide_1_06_24)

guide_foundation(1_06_25 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.25-std-chrono-system-clock/Example.cpp")
guide_test(guide_1_06_25)

guide_foundation(1_06_26 20 "1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.26-std-chrono-duration/Example.cpp")
guide_test(guide_1_06_26)

guide_foundation(1_07_01 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.01-std-size-t/Example.cpp")
guide_test(guide_1_07_01)

guide_foundation(1_07_02 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.02-std-uint32-t/Example.cpp")
guide_test(guide_1_07_02)

guide_foundation(1_07_03 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.03-std-numeric-limits/Example.cpp")
guide_test(guide_1_07_03)

guide_foundation(1_07_04 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.04-std-endian/Example.cpp")
guide_test(guide_1_07_04)

guide_foundation(1_07_05 23 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.05-std-byteswap/Example.cpp")
guide_test(guide_1_07_05)

guide_foundation(1_07_06 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.06-std-errc/Example.cpp")
guide_test(guide_1_07_06)

guide_foundation(1_07_07 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.07-std-error-code/Example.cpp")
guide_test(guide_1_07_07)

guide_foundation(1_07_08 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.08-std-system-error/Example.cpp")
guide_test(guide_1_07_08)

guide_foundation(1_07_09 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.09-assert/Example.cpp")
guide_test(guide_1_07_09)

guide_foundation(1_07_10 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.10-std-source-location/Example.cpp")
guide_test(guide_1_07_10)

guide_foundation(1_07_11 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.11-noexcept/Example.cpp")
guide_test(guide_1_07_11)

guide_foundation(1_07_12 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.12-extern-C/counter.c" "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.12-extern-C/main.cpp")
guide_test(guide_1_07_12)

guide_foundation(1_07_13 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.13-Static-assert/Example.c")
guide_test(guide_1_07_13)

guide_foundation(1_07_14 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.14-Alignas/Example.c")
guide_test(guide_1_07_14)

guide_foundation(1_07_15 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.15-Atomic/Example.c")
guide_test(guide_1_07_15)

guide_foundation(1_07_16 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.16-atomic-load-explicit/Example.c")
guide_test(guide_1_07_16)

guide_foundation(1_07_17 20 "1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.17-atomic-store-explicit/Example.c")
guide_test(guide_1_07_17)

guide_example(guide_stdlib_fs 20 "Examples/stdlib_fs/main.cpp")
target_include_directories(guide_stdlib_fs PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_stdlib_fs ARGS fresh-directory)

guide_example(guide_shortcut_model 20 "Examples/shortcut_model/main.cpp")
target_include_directories(guide_shortcut_model PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_shortcut_model ARGS new-shortcut-fixture)

guide_example(guide_desktop_ports 20 "Examples/desktop_ports/main.cpp")
target_include_directories(guide_desktop_ports PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_desktop_ports)

guide_example(guide_tensor_infer 20 "Examples/tensor_infer/main.cpp")
target_include_directories(guide_tensor_infer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_tensor_infer)

guide_example(guide_cpu_tensor 20 "Examples/cpu_tensor/main.cpp")
target_include_directories(guide_cpu_tensor PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_cpu_tensor)

guide_example(guide_autodiff 20 "Examples/autodiff/main.cpp")
target_include_directories(guide_autodiff PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_autodiff ARGS linear-checkpoint.txt)

guide_example(guide_dense_models 20 "Examples/dense_models/main.cpp")
target_include_directories(guide_dense_models PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_dense_models)

guide_example(guide_vision 20 "Examples/vision/main.cpp")
target_include_directories(guide_vision PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_vision)

guide_example(guide_language 20 "Examples/language/main.cpp")
target_include_directories(guide_language PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_language)

guide_example(guide_transformer 20 "Examples/transformer/main.cpp")
target_include_directories(guide_transformer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_transformer ARGS transformer-checkpoint.txt)

guide_example(guide_gpu_core 20 "Examples/gpu_core/main.cpp")
target_include_directories(guide_gpu_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_gpu_core)

guide_example(guide_crt_pipes 20 "Examples/crt_pipes/main.cpp")
target_include_directories(guide_crt_pipes PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_crt_pipes)

guide_example(guide_sse_parser 20 "Examples/http_inference/test_sse.cpp")
guide_test(guide_sse_parser)
guide_example(guide_onnx_fixture 20 "Examples/onnx_inference/make_fixture.cpp")
guide_test(guide_onnx_fixture ARGS identity.onnx)

add_library(guide_plugin SHARED "Examples/plugins/plugin.c")
target_compile_definitions(guide_plugin PRIVATE CCREF_PLUGIN_BUILD)
guide_example(guide_plugin_host 20 "Examples/plugins/host.cpp")
target_link_libraries(guide_plugin_host PRIVATE ${CMAKE_DL_LIBS})
guide_test(guide_plugin_host ARGS $<TARGET_FILE:guide_plugin>)

if(UNIX)
    guide_example(guide_posix_files 20 "Examples/posix_files/main.cpp")
    guide_test(guide_posix_files ARGS .)
    guide_example(guide_posix_process 20 "Examples/posix_process/main.cpp")
    guide_test(guide_posix_process)
    guide_example(guide_posix_spawn_pipes 20 "Examples/posix_spawn_pipes/main.cpp")
    guide_test(guide_posix_spawn_pipes)
    guide_example(guide_posix_ipc 20 "Examples/posix_ipc/main.cpp")
    guide_test(guide_posix_ipc ARGS ipc-pipes pipe-only)
    option(GUIDE_TEST_LOCAL_IPC "Run socket and POSIX shared-memory smoke tests" OFF)
    if(GUIDE_TEST_LOCAL_IPC AND BUILD_TESTING)
        file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/fixtures/ipc-full")
        add_test(NAME guide_posix_ipc_full
            COMMAND "${CMAKE_COMMAND}"
                "-DEXAMPLE=$<TARGET_FILE:guide_posix_ipc>"
                "-DCASE_DIRECTORY=${CMAKE_CURRENT_BINARY_DIR}/fixtures/ipc-full"
                -DARGUMENTS=full
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunExample.cmake")
        set_tests_properties(guide_posix_ipc_full PROPERTIES TIMEOUT 20)
    endif()
    find_program(GUIDE_BASH_EXECUTABLE bash)
    if(GUIDE_BASH_EXECUTABLE AND BUILD_TESTING)
        add_test(NAME guide_bash_shortcuts
            COMMAND "${GUIDE_BASH_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/Examples/posix_rc/check.sh"
                "${CMAKE_CURRENT_BINARY_DIR}/fixtures/bash-shortcuts")
        set_tests_properties(guide_bash_shortcuts PROPERTIES TIMEOUT 20)
    endif()
endif()

if(MINGW)
    target_link_options(guide_plugin_host PRIVATE -municode)
endif()

if(WIN32)
    guide_example(guide_win_files 20 "Examples/win_files/main.cpp")
    guide_test(guide_win_files ARGS native-file-fixture)
    guide_example(guide_win_proc 20 "Examples/win_proc/main.cpp")
    guide_test(guide_win_proc)
    guide_example(guide_win_ipc 20 "Examples/win_ipc/main.cpp")
    guide_test(guide_win_ipc)
    guide_example(guide_win_launch 20 "Examples/win_launch/main.cpp")
    guide_test(guide_win_launch)
    guide_example(guide_cmd_install 20 "Examples/cmd_install/main.cpp")
    target_link_libraries(guide_cmd_install PRIVATE advapi32)
    guide_test(guide_cmd_install ARGS preview "C:/Dev/Shortcuts/macros.txt")
    if(MINGW)
        foreach(target guide_win_files guide_win_launch guide_cmd_install)
            target_link_options(${target} PRIVATE -municode)
        endforeach()
    endif()
endif()

option(GUIDE_BUILD_SDL3 "Build SDL3 windows and SDL GPU examples" OFF)
option(GUIDE_BUILD_IMGUI "Build the SDL3 and Dear ImGui overlay" OFF)
option(GUIDE_BUILD_QT6 "Build the Qt6 tray example" OFF)
option(GUIDE_BUILD_HTTP "Build the libcurl and JSON inference client" OFF)
option(GUIDE_BUILD_LLAMA "Build native GGUF inference with the pinned llama.cpp checkout" OFF)
option(GUIDE_BUILD_ONNX "Build ONNX Runtime session and provider examples" OFF)
option(GUIDE_BUILD_VULKAN "Build the Vulkan 1.3 matrix example" OFF)
option(GUIDE_BUILD_CUDA "Build CUDA and cuBLAS matrix examples" OFF)
option(GUIDE_BUILD_METAL "Build native macOS Metal and menu-bar examples" OFF)
option(GUIDE_BUILD_NATIVE_DESKTOP "Build the Win32 or X11 desktop example" OFF)
option(GUIDE_BUILD_PORTAL "Build the Linux GlobalShortcuts portal example" OFF)

if(GUIDE_BUILD_SDL3)
    add_subdirectory(Examples/sdl_window)
    add_subdirectory(Examples/SDL_gpu)
endif()

if(GUIDE_BUILD_IMGUI)
    add_subdirectory(Examples/imgui_overlay)
endif()

if(GUIDE_BUILD_QT6)
    add_subdirectory(Examples/qt_tray)
endif()

if(GUIDE_BUILD_HTTP)
    add_subdirectory(Examples/http_inference)
endif()

if(GUIDE_BUILD_LLAMA)
    add_subdirectory(Examples/llama_native)
endif()

if(GUIDE_BUILD_ONNX)
    add_subdirectory(Examples/onnx_inference)
endif()

if(GUIDE_BUILD_VULKAN)
    add_subdirectory(Examples/vulkan_gemm)
endif()

if(GUIDE_BUILD_PORTAL)
    add_subdirectory(Examples/portal_hotkey)
endif()

if(GUIDE_BUILD_CUDA)
    enable_language(CUDA)
    find_package(CUDAToolkit REQUIRED)
    add_executable(guide_cuda_gemm Examples/cuda_gemm/main.cu)
    set_target_properties(guide_cuda_gemm PROPERTIES CUDA_STANDARD 20 CUDA_STANDARD_REQUIRED ON)
    target_link_libraries(guide_cuda_gemm PRIVATE CUDA::cudart CUDA::cublas)
endif()

if(GUIDE_BUILD_METAL)
    if(NOT APPLE)
        message(FATAL_ERROR "The Metal and AppKit examples require macOS")
    endif()
    enable_language(OBJCXX)
    add_executable(guide_metal_gemm Examples/metal_gemm/main.mm)
    add_executable(guide_mac_tray Examples/mac_tray/main.mm)
    foreach(target guide_metal_gemm guide_mac_tray)
        target_compile_options(${target} PRIVATE -fobjc-arc)
        set_target_properties(${target} PROPERTIES
            OBJCXX_STANDARD 20 OBJCXX_STANDARD_REQUIRED ON)
    endforeach()
    target_link_libraries(guide_metal_gemm PRIVATE
        "-framework Foundation" "-framework Metal" "-framework MetalPerformanceShaders")
    target_link_libraries(guide_mac_tray PRIVATE "-framework AppKit" "-framework Carbon")
endif()

if(GUIDE_BUILD_NATIVE_DESKTOP)
    if(WIN32)
        guide_example(guide_win_tray 20 Examples/win_tray/main.cpp)
        target_link_libraries(guide_win_tray PRIVATE user32 shell32)
    elseif(UNIX AND NOT APPLE)
        find_package(X11 REQUIRED)
        guide_example(guide_x11_hotkey 20 Examples/x11_hotkey/main.cpp)
        target_link_libraries(guide_x11_hotkey PRIVATE X11::X11)
    endif()
endif()

include(cmake/IndexExamples.cmake)

find_package(Python3 QUIET COMPONENTS Interpreter)
if(BUILD_TESTING AND Python3_Interpreter_FOUND)
    add_test(NAME guide_index_integrity
        COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/update_guide.py" --check)
endif()
