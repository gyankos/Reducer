cmake_minimum_required(VERSION 3.31)
project(reduced CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 99)
add_definitions(-O3 -D__STDC_CONSTANT_MACROS -D__STDC_FORMAT_MACROS -D__STDC_LIMIT_MACROS)

if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
	# require at least gcc 4.8
	if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS 8)
		message(FATAL_ERROR "GCC version must be at least 8!")
	endif()
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
	# require at least clang 3.2
	if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS 6)
		message(FATAL_ERROR "Clang version must be at least 6!")
	endif()
else()
	message(WARNING "You are using an unsupported compiler! Compilation has only been tested with Clang and GCC.")
endif()

include_directories(include)

set(CMAKE_MODULE_PATH
		"${CMAKE_MODULE_PATH}"
		"${CMAKE_ROOT_DIR}/cmake/Modules"
		"${CMAKE_CURRENT_SOURCE_DIR}/CMakeModules")

find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)
find_package(Graphviz REQUIRED)
find_package(Threads REQUIRED)

# by default, tests are enabled
set(LYDIA_ENABLE_TESTS OFF)
# by default, benchmark are enabled
set(LYDIA_ENABLE_BENCHMARK ON)

add_subdirectory (third_party EXCLUDE_FROM_ALL)

add_library(cudd OBJECT src/cudd/cuddAddAbs.c  src/cudd/cuddObj.cc
	src/cudd/cuddAddApply.c src/cudd/cuddAddFind.c src/cudd/cuddAddInv.c
	src/cudd/cuddAddIte.c src/cudd/cuddAddNeg.c src/cudd/cuddAddWalsh.c
	src/cudd/cuddAndAbs.c src/cudd/cuddAnneal.c src/cudd/cuddApa.c
	src/cudd/cuddAPI.c src/cudd/cuddApprox.c src/cudd/cuddBddAbs.c
	src/cudd/cuddBddCorr.c src/cudd/cuddBddIte.c src/cudd/cuddBridge.c
	src/cudd/cuddCache.c src/cudd/cuddCheck.c src/cudd/cuddClip.c
	src/cudd/cuddCof.c src/cudd/cuddCompose.c src/cudd/cuddDecomp.c
	src/cudd/cuddEssent.c src/cudd/cuddExact.c src/cudd/cuddExport.c
	src/cudd/cuddGenCof.c src/cudd/cuddGenetic.c src/cudd/cuddGroup.c
	src/cudd/cuddHarwell.c src/cudd/cuddInit.c src/cudd/cuddInteract.c
	src/cudd/cuddLCache.c src/cudd/cuddLevelQ.c src/cudd/cuddLinear.c
	src/cudd/cuddLiteral.c src/cudd/cuddMatMult.c src/cudd/cuddPriority.c
	src/cudd/cuddRead.c src/cudd/cuddRef.c src/cudd/cuddReorder.c
	src/cudd/cuddSat.c src/cudd/cuddSign.c src/cudd/cuddSolve.c
	src/cudd/cuddSplit.c src/cudd/cuddSubsetHB.c src/cudd/cuddSubsetSP.c
	src/cudd/cuddSymmetry.c src/cudd/cuddTable.c src/cudd/cuddUtil.c
	src/cudd/cuddWindow.c src/cudd/cuddZddCount.c src/cudd/cuddZddFuncs.c
	src/cudd/cuddZddGroup.c src/cudd/cuddZddIsop.c src/cudd/cuddZddLin.c
	src/cudd/cuddZddMisc.c src/cudd/cuddZddPort.c src/cudd/cuddZddReord.c
	src/cudd/cuddZddSetop.c src/cudd/cuddZddSymm.c src/cudd/cuddZddUtil.c
	src/cudd/cpu_stats.c
	src/cudd/cpu_time.c src/cudd/cstringstream.c src/cudd/datalimit.c
	src/cudd/pathsearch.c src/cudd/pipefork.c src/cudd/prtime.c
	src/cudd/safe_mem.c src/cudd/strsav.c src/cudd/texpand.c src/cudd/ucbqsort.c
	src/cudd/st.c src/cudd/epd.c
       src/cudd/mtrBasic.c src/cudd/mtrGroup.c)


FLEX_TARGET(monaLexer src/mona/scanner.lpp ${CMAKE_CURRENT_SOURCE_DIR}/gen/mona/mona_scanner.yy.cpp DEFINES_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/mona/mona_scanner.h)
BISON_TARGET(monaParser src/mona/parser.ypp ${CMAKE_CURRENT_SOURCE_DIR}/gen/mona/mona_parser.tab.cpp DEFINES_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/mona/mona_parser.h)
ADD_FLEX_BISON_DEPENDENCY(monaLexer monaParser)

add_library(mona OBJECT src/mona/analyze.c src/mona/gta_analyze.c
		src/mona/analyze_acceptance.c
		src/mona/ast.cpp
		src/mona/astdump.cpp
		src/mona/gta_basic.c
		src/mona/basic.c
		src/mona/bdd.c
		src/mona/bdd_cache.c
		src/mona/bdd_double.c
		src/mona/bdd_dump.c
		src/mona/bdd_external.c
		src/mona/bdd_manager.c
		src/mona/bdd_trace.c
		src/mona/code.cpp
		src/mona/codedump.cpp
		src/mona/codesubst.cpp
		src/mona/codetable.cpp
		src/mona/copy.c
		src/mona/dfa.c
		src/mona/dlmalloc.c
		src/mona/dyn.c
		src/mona/gta_external.c
		src/mona/external.c
		src/mona/freevars.cpp
		src/mona/gta.c
		src/mona/hash.c
		src/mona/ident.cpp
		src/mona/lib.cpp
		src/mona/gta_makebasic.c
		src/mona/makebasic.c
		src/mona/makeguide.cpp
		src/mona/mem.c
		src/mona/minimize.c
		src/mona/gta_minimize.c
		src/mona/negation.c
		src/mona/offsets.cpp
		src/mona/pairhash.c
		src/mona/predlib.cpp
		src/mona/prefix.c
		src/mona/printdfa.c
		src/mona/printgta.c
		src/mona/printline.cpp
		src/mona/gta_product.c
		src/mona/product.c
		src/mona/project.c
		src/mona/gta_project.c
		src/mona/projset.c
		src/mona/quotient.c
		src/mona/reachable.c
		src/mona/reduce.cpp
		src/mona/replace_indices.c
		src/mona/restrict.c
		src/mona/signature.cpp
		src/mona/st_dfa.cpp
		src/mona/st_gta.cpp
		src/mona/subsets.c
		src/mona/symboltable.cpp
		src/mona/timer.cpp
		src/mona/types.c
		src/mona/untyped.cpp
		src/mona/dfalib.c
		${BISON_monaParser_OUTPUTS}
		${FLEX_monaLexer_OUTPUTS}
		src/mona/gtalib.c
)



add_executable(mona_main
		src/mona/mona.cpp)
target_link_libraries(mona_main mona)

add_executable(dfa2dot src/mona/dfa2dot.cpp)
target_link_libraries(dfa2dot mona)

add_executable(gta2dot src/mona/gta2dot.cpp)
target_link_libraries(gta2dot mona)


BISON_TARGET(parser src/ltlf2fol/ltlparser.y ${CMAKE_CURRENT_SOURCE_DIR}/gen/l2f/ltlparser.c DEFINES_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/l2f/ltlparser.h)
FLEX_TARGET(lexer src/ltlf2fol/ltllexer.l ${CMAKE_CURRENT_SOURCE_DIR}/gen/l2f/ltllexer.c DEFINES_FILE ${CMAKE_CURRENT_SOURCE_DIR}/gen/l2f/ltllexer.h)
ADD_FLEX_BISON_DEPENDENCY(lexer parser)

include_directories(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

add_library(ltlf_translation OBJECT src/ltlf2fol/ltlf2fol.cpp src/ltlf2fol/ltl_formula.c src/ltlf2fol/trans.c src/ltlf2fol/utility.cpp ${BISON_parser_OUTPUTS} ${FLEX_lexer_OUTPUTS})

add_executable(ltlf2fol src/ltlf2fol/ltlf2fol_main.cpp )
target_link_libraries(ltlf2fol ltlf_translation)

#add_executable(readFormula main.cpp)
add_executable(ltlf2fol_translate src/ltlf2fol/translate.cpp)
#target_link_libraries(readFormula ltlf_translation)
target_link_libraries(ltlf2fol_translate ltlf_translation)

add_library(synthesis OBJECT src/synthesis/Common.cpp src/synthesis/DFA.cpp src/synthesis/InputFirst.cpp src/synthesis/syn.cpp)
#include_directories(${CUDD_INCLUDE_DIRS})
target_link_libraries(synthesis cudd)
#add_executable(synth synStrategy.cpp)
add_executable(Syft src/synthesis/main.cpp)

target_link_libraries(Syft synthesis cudd)
#target_link_libraries(synth synthesis ${CUDD_LIBRARIES})

FLEX_TARGET(LTLfLydiaLexer include/lydia/parser/ltlf/lexer.l ${CMAKE_CURRENT_SOURCE_DIR}/include/lydia/parser/ltlf/lexer.yy.cc)
BISON_TARGET(LTLfLydiaParser include/lydia/parser/ltlf/parser.yy ${CMAKE_CURRENT_SOURCE_DIR}/include/lydia/parser/ltlf/parser.tab.cc )
ADD_FLEX_BISON_DEPENDENCY(LTLfLydiaLexer LTLfLydiaParser)
FLEX_TARGET(LDLfLydiaLexer include/lydia/parser/ldlf/lexer.l ${CMAKE_CURRENT_SOURCE_DIR}/include/lydia/parser/ldlf/lexer.yy.cc)
BISON_TARGET(LDLfLydiaParser include/lydia/parser/ldlf/parser.yy ${CMAKE_CURRENT_SOURCE_DIR}/include/lydia/parser/ldlf/parser.tab.cc )
ADD_FLEX_BISON_DEPENDENCY(LDLfLydiaLexer LDLfLydiaParser)



##configure directories
#set (LIBRARY_MODULE_PATH "${PROJECT_SOURCE_DIR}/lib")
#set (LIBRARY_SRC_PATH  "${LIBRARY_MODULE_PATH}/src" )
#set (LIBRARY_INCLUDE_PATH  "${LIBRARY_MODULE_PATH}/include")

#set includes
include_directories (${LIBRARY_INCLUDE_PATH} ${THIRD_PARTY_INCLUDE_PATH})
include_directories (${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})
include_directories(gen/l2f)
include_directories(gen/ldlf)
include_directories(gen/ltlf)
include_directories(gen/mona)

#set sources
file (GLOB_RECURSE L_LIB_HEADER_FILES "include/lydia/*.hpp" include/lydia/*.h include/lydia/*.hh )
file (GLOB_RECURSE L_LIB_SOURCE_FILES "src/lydia/*.cpp" src/lydia/*.cpp src/lydia/*.cc)

#set library
add_library (lydia
		OBJECT
		${L_LIB_SOURCE_FILES}
		${L_LIB_HEADER_FILES}
		${BISON_LTLfLydiaParser_OUTPUTS}
		${BISON_LDLfLydiaParser_OUTPUTS}
		${FLEX_LTLfLydiaLexer_OUTPUTS}
		${FLEX_LDLfLydiaLexer_OUTPUTS})

target_link_libraries(lydia
		cudd
		mona
		synthesis ltlf_translation
		${GRAPHVIZ_LIBRARIES}
		${FLEX_LIBRARIES}
		${BISON_LIBRARIES})

add_executable (lydia_bin src/lydia_main.cpp)

#add the library
target_link_libraries (lydia_bin cudd
		mona
		synthesis ltlf_translation
		${GRAPHVIZ_LIBRARIES}
		${FLEX_LIBRARIES}
		${BISON_LIBRARIES} lydia Threads::Threads)
set_target_properties(lydia PROPERTIES OUTPUT_NAME lydia)

#export vars
#set (LIBRARY_INCLUDE_PATH  ${LIBRARY_INCLUDE_PATH} PARENT_SCOPE)
#set (LIB_NAME ${LIB_NAME} PARENT_SCOPE)

BISON_TARGET(MyParser third_party/ltlparser/grammar/ltlparser.y ${CMAKE_CURRENT_SOURCE_DIR}/third_party/ltlparser/ltlparser.c)
FLEX_TARGET(MyScanner third_party/ltlparser/grammar/ltllexer.l ${CMAKE_CURRENT_SOURCE_DIR}/third_party/ltlparser/ltllexer.c)
ADD_FLEX_BISON_DEPENDENCY(MyScanner MyParser)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(submodules)
include_directories(third_party/minisat/)
include_directories(include)
include_directories(third_party/ltlparser)

add_library(aaltaf OBJECT ${BISON_MyParser_OUTPUTS}
		${FLEX_MyScanner_OUTPUTS}
		src/aaltaf/util/utility.cpp
		src/aaltaf/utility.cpp
		src/aaltaf/formula/aalta_formula.cpp
		src/aaltaf/formula/olg_formula.cpp
		src/aaltaf/formula/olg_item.cpp
		third_party/minisat/core/Solver.cc
		src/aaltaf/aaltasolver.cpp
		src/aaltaf/solver.cpp
		src/aaltaf/carsolver.cpp
		third_party/ltlparser/ltl_formula.c
		src/aaltaf/ltlfchecker.cpp
		src/aaltaf/carchecker.cpp
		src/aaltaf/evidence.cpp
		third_party/ltlparser/trans.c)


add_executable(ltlsolver
		src/aaltaf/main.cpp)
target_link_libraries(ltlsolver z aaltaf)

#install(TARGETS bdd synth synthesis
install(TARGETS Syft synthesis
		RUNTIME DESTINATION bin
		LIBRARY DESTINATION lib
)

INSTALL (
		DIRECTORY ${CMAKE_SOURCE_DIR}/include/synthesis
		DESTINATION include
		FILES_MATCHING PATTERN "*.h*")



install(TARGETS ltlf2fol
		RUNTIME DESTINATION bin
)


add_executable(reduced main.cpp)
