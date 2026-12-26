SRCDIR := src
OBJDIR := obj
BINDIR := bin
INCDIR := include
BIN := trva

CXX := clang++
CXXFLAGS := -std=c++17 -pedantic -Weverything -Wno-c++98-compat -Og -g
LDFLAGS  :=
MDFLAGS  := -MMD -MP
CPPFLAGS := -I$(INCDIR)

# user commands
.PHONY: all clean distclean
all: $(BINDIR)/$(BIN) $(BINDIR)/test

clean:
	rm -f $(OBJDIR)/*.o

distclean:
	rm -rf $(OBJDIR)
	rm -rf $(BINDIR)

# build recipes
sources := $(wildcard $(SRCDIR)/*.cpp)
objects := $(sources:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

$(OBJDIR):
	mkdir -p $@
$(BINDIR):
	mkdir -p $@

$(BINDIR)/$(BIN): $(objects) | $(BINDIR)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

$(objects): $(OBJDIR)/%.o : $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) $(MDFLAGS) -c $< -o $@

-include $(OBJDIR)/*.d
