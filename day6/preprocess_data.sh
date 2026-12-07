#!/usr/bin/env bash

if [ -z "$1" ]
  then
    echo "No argument supplied"
fi

sed 's/[-,]/ /g' $1 | awk -F' ' '
BEGIN{OFS=" "}
{
	if (NF < 5) {
		for (i=NF+1; i<=5; i++) {
			$i = -1
		}
	}
	print
}'
