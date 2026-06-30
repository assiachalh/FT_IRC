CPP = c++
CPPFLAGS = -Wall -Wextra -Werror
NAME = irc
SRCS = $(shell find . -name "*.cpp")
OBJ = $(SRCS:%.cpp=%.o)

%.o : %.cpp
	$(CPP) $(CPPFLAGS) -c $< -o $@

all : $(NAME)

$(NAME) : $(OBJ)
	$(CPP) $(CPPFLAGS) $(OBJ) -o $@

clean : 
	rm -f $(OBJ)
fclean : clean
	rm -f $(NAME)
re : fclean all