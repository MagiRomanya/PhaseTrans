##
# Phase Transition Markov Chain
#
# @file
# @version 0.1


main: main.c
	cc main.c -o main -L./raylib-5.5_linux_amd64/lib -I./raylib-5.5_linux_amd64/include -l:libraylib.a -lm -O3


# end
