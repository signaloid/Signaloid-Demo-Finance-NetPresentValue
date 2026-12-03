SOURCES	=\
	main.c\
	kernel.c\
	kernel-uxhw.c\
	kernel-monte-carlo.c\
	net-present-value.cpp\
	common.c\
	utilities.c

EXTRA_LIBS= -lQuantLibB -lQuantLibA

CXXFLAGS += -std=c++14 -DBOOST_MATH_NO_LONG_DOUBLE_MATH_FUNCTIONS -mlong-double-64 -Wno-literal-range
