#!/usr/bin/env bash


if [ -z "$1" ]
  then
    echo "No argument supplied"
fi

INPUT=$1
FILENAME=`basename "$INPUT" .txt`


awk -F' ' '
BEGIN{OFS=" "}
{
	if ($8 == ">") {
		print "GT", $9
	}
	if ($8 == "<") {
		print "LT", $9
	}

	if ($4 == "+") {
		print "AD", $5
	}
	if ($4 == "-") {
		print "MI", $3
	}
}' $INPUT > "$FILENAME.day11"


