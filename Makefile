all : crashTech

crashTech : main.o age_data.o year_data.o crash_data.o crash_execution-lecture.o
	gcc main.o age_data.o year_data.o crash_data.o crash_execution-lecture.o -o crashTech

main.o : main.c age_data.h year_data.h crash_data.h
	gcc -c main.c -o main.o

age_data.o : age_data.c age_data.h
	gcc -c age_data.c -o age_data.o

year_data.o : year_data.c year_data.h
	gcc -c year_data.c -o year_data.o

crash_data.o : crash_data.c crash_data.h
	gcc -c crash_data.c -o crash_data.o

crash_execution-lecture.o : crash_execution-lecture.c crash_data.h
	gcc -c crash_execution-lecture.c -o crash_execution-lecture.o

clean :
	rm -f *.o crashTech
