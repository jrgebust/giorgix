CC = g++
CFLAGS = -p -g -Wall -O3 -std=c++0x
LDFLAGS = -lstdc++

giorgix : gamestate.o board.o piece.o square.o wgiorgix.o giorgix.o gdebug.o gperf.o move.o
	${CC} ${CFLAGS} gamestate.o board.o piece.o square.o wgiorgix.o move.o ${LDFLAGS} -o wgiorgix
	${CC} ${CFLAGS} gamestate.o board.o piece.o square.o giorgix.o move.o ${LDFLAGS} -o giorgix
	${CC} ${CFLAGS} gamestate.o board.o piece.o square.o gdebug.o move.o ${LDFLAGS} -o gdebug
	${CC} ${CFLAGS} gamestate.o board.o piece.o square.o gperf.o move.o ${LDFLAGS} -o gperf

board.o : board.cpp
	${CC} ${CFLAGS} -c board.cpp

square.o : square.cpp
	${CC} ${CFLAGS} -c square.cpp

piece.o : piece.cpp
	${CC} ${CFLAGS} -c piece.cpp

move.o : move.cpp
	${CC} ${CFLAGS} -c move.cpp

gamestate.o : gamestate.cpp
	${CC} ${CFLAGS} -c gamestate.cpp

wgiorgix.o : wgiorgix.cpp
	${CC} ${CFLAGS} -c wgiorgix.cpp

giorgix.o : giorgix.cpp
	${CC} ${CFLAGS} -c giorgix.cpp

gdebug.o : gdebug.cpp
	${CC} ${CFLAGS} -c gdebug.cpp

gperf.o : gperf.cpp
	${CC} ${CFLAGS} -c gperf.cpp

clean: 
	rm -rf wgiorgix giorgix gdebug gperf *.o
