CXX := g++
CXXFLAGS := -I ./inc -std=c++11
LINKFLAGS := -pedantic -fomit-frame-pointer -funroll-all-loops -O3 -g


GREEN := '\033[0;32m'
NO_COLOR='\033[0m'

SRCDIR := src
OBJDIR := obj
INCDIR := inc
SRCS := $(wildcard $(SRCDIR)/*.cpp)
OBJS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.d,$(SRCS))

TESTDIR := testcase
OUTPUTDIR := result
VISUALDIR := visualize
LIB_DIR := /usr/local/lib64/

.PHONY: all clean test1 draw

TARGET = Legalizer

all: $(TARGET)

#to tell the compiler where the missiong library is 
export LD_LIBRARY_PATH := $(LIB_DIR):$(LD_LIBRARY_PATH)

$(OBJDIR):
	@mkdir $(OBJDIR)

Legalizer: main.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $(LINKFLAGS) $^ -o $@

-include $(DEPS)

#these %.o will be run when we use the OBJS, then it will find the src.cpp and use it
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR) Makefile
	$(CXX) $(CXXFLAGS) $(LINKFLAGS) -MMD -c $< -o $@

#=======================================================
#                Test Area
#=======================================================

test1: | $(OUTPUTDIR)
	@./Legalizer $(TESTDIR)/testcase1_16900.lg $(TESTDIR)/testcase1_16900.opt $(OUTPUTDIR)/testcase1_16900_post.lg $(OUTPUTDIR)/testcase1_16900.drawlg $(OUTPUTDIR)/testcase1_16900_2.drawlg
	@./Evaluator testcase/testcase1_16900.lg testcase/testcase1_16900.opt result/testcase1_16900_post.lg

draw1: | $(VISUALDIR)
	@python3 $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_16900.drawlg $(VISUALDIR)/testcase1_16900.png

test2: | $(OUTPUTDIR)
	@./Legalizer $(TESTDIR)/testcase2_100.lg $(TESTDIR)/testcase2_100.opt $(OUTPUTDIR)/testcase2_100_post.lg $(OUTPUTDIR)/testcase2_100.drawlg $(OUTPUTDIR)/testcase2_100_2.drawlg
	@./Evaluator testcase/testcase2_100.lg testcase/testcase2_100.opt result/testcase2_100_post.lg

draw2: | $(VISUALDIR)
	@python3 $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase2_100.drawlg $(VISUALDIR)/testcase2_100.png

test3: | $(OUTPUTDIR)
	@./Legalizer $(TESTDIR)/testcase1_ALL0_5000.lg $(TESTDIR)/testcase1_ALL0_5000.opt $(OUTPUTDIR)/testcase1_ALL0_5000_post.lg $(OUTPUTDIR)/testcase1_ALL0_5000.drawlg $(OUTPUTDIR)/testcase1_ALL0_5000_2.drawlg
	@./Evaluator testcase/testcase1_ALL0_5000.lg testcase/testcase1_ALL0_5000.opt result/testcase1_ALL0_5000_post.lg

draw3: | $(VISUALDIR)
	@python3 $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_ALL0_5000.drawlg $(VISUALDIR)/testcase1_ALL0_5000.png


test_all : | $(OUTPUTDIR)
	@./Legalizer $(TESTDIR)/testcase1_16900.lg $(TESTDIR)/testcase1_16900.opt $(OUTPUTDIR)/testcase1_16900_post.lg $(OUTPUTDIR)/testcase1_16900.drawlg $(OUTPUTDIR)/testcase1_16900_2.drawlg
	@./Evaluator testcase/testcase1_16900.lg testcase/testcase1_16900.opt result/testcase1_16900_post.lg
	@echo $(GREEN)testcase1_16900 pass!$(NO_COLOR)
	@./Legalizer $(TESTDIR)/testcase2_100.lg $(TESTDIR)/testcase2_100.opt $(OUTPUTDIR)/testcase2_100_post.lg $(OUTPUTDIR)/testcase2_100.drawlg $(OUTPUTDIR)/testcase2_100_2.drawlg
	@./Evaluator testcase/testcase2_100.lg testcase/testcase2_100.opt result/testcase2_100_post.lg
	@echo $(GREEN)testcase2_100 pass!$(NO_COLOR)
	@./Legalizer $(TESTDIR)/testcase1_ALL0_5000.lg $(TESTDIR)/testcase1_ALL0_5000.opt $(OUTPUTDIR)/testcase1_ALL0_5000_post.lg $(OUTPUTDIR)/testcase1_ALL0_5000.drawlg $(OUTPUTDIR)/testcase1_ALL0_5000_2.drawlg
	@./Evaluator testcase/testcase1_ALL0_5000.lg testcase/testcase1_ALL0_5000.opt result/testcase1_ALL0_5000_post.lg
	@echo $(GREEN)testcase1_ALL0_5000 pass!$(NO_COLOR)
	@echo $(GREEN)all pass!$(NO_COLOR)

draw_all:
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_16900.drawlg $(VISUALDIR)/testcase1_16900_ori.png
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_ALL0_5000.drawlg $(VISUALDIR)/testcase1_ALL0_5000_ori.png
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase2_100.drawlg $(VISUALDIR)/testcase2_100_ori.png
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_16900_2.drawlg $(VISUALDIR)/testcase1_16900_after.png
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase1_ALL0_5000_2.drawlg $(VISUALDIR)/testcase1_ALL0_5000_after.png
	@python $(VISUALDIR)/visualizer.py $(OUTPUTDIR)/testcase2_100_2.drawlg $(VISUALDIR)/testcase2_100_after.png


110511210: | 110511210
	@mkdir 110511210

tar: clean
	tar --exclude="./result" 		\
	--exclude="./visualize/*.png" 	\
	--exclude="./visualize/venv" 	\
	--exclude="./presentation" 		\
	--exclude="./obj" 				\
	--exclude="./evaluator_file" 	\
	--exclude="./.vscode" 			\
	--exclude="./.git" 				\
	--exclude="./function_test" 	\
	-cvzf ../final_project.tar.gz ./
	@mv ../final_project.tar.gz ./



$(OUTPUTDIR):
	@mkdir $(OUTPUTDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET) final_project.tar.gz