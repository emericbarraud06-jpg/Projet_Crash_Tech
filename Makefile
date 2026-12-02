all : crashTech

crashTech : main.o age_data.o year_data.o crash_data.o crash_execution-lecture.o
	gcc main.o age_data.o year_data.o crash_data.o crash_execution-lecture.o -o crashTech

main.o : src/main.c include/age_data.h include/year_data.h include/crash_data.h
	gcc -Iinclude -c src/main.c -o main.o

age_data.o : src/age_data.c include/age_data.h
	gcc -Iinclude -c src/age_data.c -o age_data.o

year_data.o : src/year_data.c include/year_data.h
	gcc -Iinclude -c src/year_data.c -o year_data.o

crash_data.o : src/crash_data.c include/crash_data.h
	gcc -Iinclude -c src/crash_data.c -o crash_data.o

crash_execution-lecture.o : src/crash_execution-lecture.c include/crash_data.h
	gcc -Iinclude -c src/crash_execution-lecture.c -o crash_execution-lecture.o

clean :
	rm -f *.o crashTech
