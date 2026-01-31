#!/bin/bash

# Test určený pro první domácí úlohu do předmětu IAL by xschwao00.
# Skript umístěte do složky s celým zadáním.
# spuštění: bash test_all.sh

RED='\033[0;31m'
GREEN='\033[1;32m'
BLUE='\033[1;34m'
NC='\033[0m'

test () {
	NAME="$1"
	echo -e "${BLUE}*** TESTING $NAME ***${NC}"
	cd "$NAME"
	make
	
	if [[ ! -e "$NAME-test" ]]
	then
		echo -e "\n${RED}MAKE FAILED!${NC}\n"
		cd ../
		return
	fi

	./"$NAME"-test > muj_vystup
	DIFF=$(diff "$NAME"-test.out muj_vystup)

	if [[ "$DIFF" == "" ]]
	then
		echo -e "\n${GREEN}PASSED!${NC}\n"
	else
		echo -e "\n${RED}FAILED!${NC}\nDIFF:\n$DIFF\n"
	fi
	
	rm muj_vystup
	cd ../
}

clear

for item in *
do
	if [[ -d $item ]]
	then
		test $item
	fi
done
