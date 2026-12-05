#include <cstdint>

enum class Command : uint8_t {
    Stop, Open, Close, LiftUp, LiftDown
};

enum class State : uint8_t {
    Idle, Moving, Stopped, Fault
};

struct ServoTargets {
    uint16_t servo1_us;
    uint16_t servo2_us;
};

static State state = State::Idle;
static ServoTargets target{1500, 1500};

void stopMotion() {
    state = State::Stopped;
}

void setServoTargets(uint16_t s1_us, uint16_t s2_us) {
    target = {s1_us, s2_us};
}

void processCommand(Command cmd, bool emergencyStop) {
    if (emergencyStop || cmd == Command::Stop) {
        stopMotion();
        return;
    }

    switch (cmd) {
        case Command::Open:
            setServoTargets(1100, 1900);
            state = State::Moving;
            break;
        case Command::Close:
            setServoTargets(1900, 1100);
            state = State::Moving;
            break;
        case Command::LiftUp:
            setServoTargets(1500, 1900);
            state = State::Moving;
            break;
        case Command::LiftDown:
            setServoTargets(1500, 1100);
            state = State::Moving;
            break;
        case Command::Stop:
            stopMotion();
            break;
    }
}

int main() {
    return 0;
}
