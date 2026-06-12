CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = ExamGuard

SRCS = main.cpp \
       utils/DisplayHelper.cpp \
       modules/BannedWordDetector.cpp \
       modules/ActivityLogger.cpp \
       modules/MonitoringStreamProcessor.cpp \
       modules/IdentityVerifier.cpp \
       modules/SuspicionRanker.cpp \
       modules/NetworkMonitor.cpp \
       modules/ConnectionHealth.cpp \
       modules/GradingDistributor.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

rebuild: clean all

.PHONY: all clean run rebuild
