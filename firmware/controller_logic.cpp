// Каркас логики VBCore G4 для проекта НТО.
// Не является готовой прошивкой: распиновка и CAN API должны быть сверены
// с используемой версией платы/SDK и финальной схемой.
// Силовые двигатели подключаются только через драйверы.

#include <cstdint>

enum class Command : uint8_t { Stop, GripOpen, GripClose, LiftUp, LiftDown, Hold };
enum class State : uint8_t { Idle, Opening, Closing, Lifting, Lowering, Fault };

struct Inputs {
    bool open_limit = false;
    bool closed_limit = false;
    bool lift_top = false;
    bool lift_bottom = false;
    bool emergency_stop = false;
};

struct Outputs { bool grip_open=false, grip_close=false, lift_up=false, lift_down=false; };
static State state = State::Idle;
static Outputs outputs{};

void allStop() { outputs = {}; state = State::Idle; }

// TODO: заменить на чтение фактических GPIO выбранной распиновки.
// TODO: принять Command из CAN0; формат сообщения в задании не задаётся.
// TODO: отправлять state/ошибки обратно по согласованному протоколу.
void processCommand(Command cmd, const Inputs& in) {
    if (in.emergency_stop) { allStop(); state = State::Fault; return; }
    switch (cmd) {
      case Command::Stop: case Command::Hold: allStop(); break;
      case Command::GripOpen:
        if (!in.open_limit) { outputs={true,false,false,false}; state=State::Opening; } else allStop(); break;
      case Command::GripClose:
        if (!in.closed_limit) { outputs={false,true,false,false}; state=State::Closing; } else allStop(); break;
      case Command::LiftUp:
        if (!in.lift_top) { outputs={false,false,true,false}; state=State::Lifting; } else allStop(); break;
      case Command::LiftDown:
        if (!in.lift_bottom) { outputs={false,false,false,true}; state=State::Lowering; } else allStop(); break;
    }
}
int main() {
    // Инициализация GPIO/CAN и цикл опроса реализуются после выбора SDK.
    // Цикл: датчики -> CAN-команда -> блокировки -> драйверы -> статус.
    return 0;
}
