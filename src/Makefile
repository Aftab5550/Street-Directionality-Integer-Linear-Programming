CXX = g++ -O3 -fPIC -fexceptions -DNDEBUG -DIL_STD
CPLEXDIR = /opt/ibm/ILOG/CPLEX_Studio2212/cplex
CONCERTDIR = /opt/ibm/ILOG/CPLEX_Studio2212/concert

INC = -I$(CPLEXDIR)/include -I$(CONCERTDIR)/include
LIB = -L$(CPLEXDIR)/lib/x86-64_linux/static_pic -L$(CONCERTDIR)/lib/x86-64_linux/static_pic
LIBS = -lilocplex -lcplex -lconcert -lm -lpthread -ldl

program: program.cc
	$(CXX) $(INC) -c program.cc -o program.o
	$(CXX) -o program program.o $(LIB) $(LIBS)

clean:
	rm -f program program.o