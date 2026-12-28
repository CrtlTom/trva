SRCDIR := src
OBJDIR := obj
BINDIR := bin
INCDIR := include
BIN := trva

CXX := clang++
CXXFLAGS := -std=c++17 -pedantic -Og -g
EXTRACXXFLAGS := -Weverything -Wno-c++98-compat -Wno-c++98-compat-pedantic \
		 -Wno-padded -Wno-exit-time-destructors -Wno-global-constructors \
		 -Wno-nrvo -Wno-covered-switch-default
LDFLAGS  :=
MDFLAGS  := -MMD -MP
CPPFLAGS := -I$(INCDIR)

# user commands
.PHONY: all clean distclean
all: $(BINDIR)/$(BIN)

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
	$(CXX) $(CXXFLAGS) $(EXTRACXXFLAGS) $(LDFLAGS) $^ -o $@

$(objects): $(OBJDIR)/%.o : $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(EXTRACXXFLAGS) $(CPPFLAGS) $(MDFLAGS) -c $< -o $@

-include $(OBJDIR)/*.d
