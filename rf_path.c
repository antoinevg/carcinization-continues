#include <stdio.h>

#include "board.h"
#include "trait_max283x.h"

int main() {
	printf("Hi traits!\n");

	board_t* board = board_init();
	trait_max283x_setup(board->dyn_max283x);

	return 0;
}


