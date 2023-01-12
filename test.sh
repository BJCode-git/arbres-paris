make clean
make all
N=5000

if [ $# -ge 1 ]
then 
	for var in "$@"
	do
		echo "$var"
	done
 
	if [ "$1" = "-v" ]
	then
		valgrind --leak-check=full --show-leak-kinds=all -s ./exe g -i les-arbres.csv -n $N
		echo "\n"
		valgrind --leak-check=full --show-leak-kinds=all -s ./exe t -i data/les-arbres.data -n $N
		echo "\n"
		valgrind --leak-check=full --show-leak-kinds=all -s ./exe b -i les-arbres.csv -n $N
		exit 0
	fi
fi

#./exe g -i les-arbres.csv -n $N
echo "\n"
#./exe t -i data/les-arbres.data -n $N -t data/t_les-arbres.res
echo "\n"
./exe b -i les-arbres.csv -n $N -t data/b_les-arbres.res
#-l 0.01
