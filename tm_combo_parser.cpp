// tm_combo_parser.cpp
// Course: Formal Automata | Project Implementation

#include <iostream>
#include <string>
#include <cctype>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Structured way to dispatch actions to the game engine
struct ActionToken {
    string type;
    string button;
    ActionToken(string t, string b) : type(t), button(b) {}
};

class GameInputBufferTM {
private:
    string current_state;
    time_point<steady_clock> last_input_time;
    double timeout_window;

public:
    GameInputBufferTM(double timeout_seconds) : current_state("q0"), timeout_window(timeout_seconds) {
        last_input_time = steady_clock::now();
    }

    void check_timeout() {
        auto current_time = steady_clock::now();
        duration<double> elapsed = current_time - last_input_time;
        
        // Enforces Buffer Expiry: Wipes special move history if player takes too long
        if (current_state != "q0" && elapsed.count() > timeout_window) {
            cout << "\n[⏱️ COMBO BUFFER EXPIRED] Cleared special move history. Back to q0." << endl;
            current_state = "q0";
        }
        last_input_time = current_time;
    }

    void process_tape(string tape) {
        check_timeout(); // Validate timing before processing new inputs
        string original_tape = tape;
        int head = 0;
        
        while (head < tape.length()) {
            char original_btn = toupper(tape[head]);
            char sym = original_btn;
            string starting_state = current_state;
            string action_type = "";
            bool combo_triggered = false;

            // --- TM STATE TRANSITION MATRIX ---
            if (current_state == "q0") {
                if (sym == 'D') { current_state = "q1"; }
                else { sym = '-'; }
            }
            else if (current_state == "q1") {
                if (sym == 'F') { current_state = "q2"; }
                else if (sym == 'D') { /* Forgiveness loop: remains in q1 */ }
                else { sym = '-'; current_state = "q0"; }
            }
            else if (current_state == "q2") {
                if (sym == 'P') { 
                    combo_triggered = true;
                    action_type = "SPECIAL_MOVE_HADOUKEN";
                    cout << "\n[🔥 HADOUKEN! SPECIAL MOVE TRIGGERED]";
                    current_state = "q0"; // Success reset back to idle
                }
                else if (sym == 'F') { /* Forgiveness loop: remains in q2 */ }
                else if (sym == 'D') { current_state = "q1"; }
                else { sym = '-'; current_state = "q0"; }
            }

            // Write modified symbol back to TM tape
            tape[head] = sym;

            // --- 🎯 THE RECONCILIATION FIX ---
            if (!combo_triggered) {
                if (original_btn == 'P') action_type = "BASIC_PUNCH";
                else if (original_btn == 'K') action_type = "BASIC_KICK";
                else if (original_btn == 'D') action_type = "MOVEMENT_DOWN";
                else if (original_btn == 'F') action_type = "MOVEMENT_FORWARD";
                else action_type = "UNKNOWN_ACTION";
            }

            ActionToken token(action_type, string(1, original_btn));
            
            cout << "\nFrame Input: " << original_btn 
                 << " | TM Transition: " << starting_state << " -> " << current_state 
                 << " | Dispatched: " << token.type;

            head++;
        }
        cout << "\n\n--------------------------------------------------" << endl;
        cout << "Input Buffer:  " << original_tape << endl;
        cout << "Output Buffer: " << tape << endl;
        cout << "--------------------------------------------------\n" << endl;
    }
};

int main() {
    // 1.5 second window to finish the special combo
    GameInputBufferTM engine(1.5);

    cout << "=== RESPONSIVE FIGHTING GAME ENGINE ===" << endl;
    cout << "Inputs: D (Down), F (Forward), P (Punch), K (Kick)" << endl;
    cout << "Hadouken Sequence: D -> F -> P (within 1.5 seconds)" << endl;
    cout << "Type 'exit' to quit.\n" << endl;

    string user_input;
    
    while (true) {
        cout << "Press button: ";
        cin >> user_input;
        
        string exit_check = "";
        for (char c : user_input) exit_check += toupper(c);
        
        if (exit_check == "EXIT") {
            cout << "\nExiting program. Goodbye!" << endl;
            break;
        }
        
        engine.process_tape(user_input);
    }
    
    return 0;
}