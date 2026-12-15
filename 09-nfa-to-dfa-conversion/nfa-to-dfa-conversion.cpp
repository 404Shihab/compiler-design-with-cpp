/*
    Problem: Convert an NFA into an Equivalent DFA

    Given a Non-Deterministic Finite Automaton (NFA) with:
    - A finite set of states
    - An input alphabet
    - A transition function that may lead to multiple states
      for a single input symbol
    - A start state
    - A set of accepting states

    Task:
    Convert the given NFA into an equivalent Deterministic
    Finite Automaton (DFA) using the Subset Construction
    Algorithm.

    Requirements:
    1. Represent each DFA state as a set of NFA states.
    2. Generate DFA states using BFS and a queue.
    3. Compute transitions for each input symbol.
    4. Identify accepting DFA states if they contain
       at least one accepting NFA state.
    5. Print all DFA states, the start state,
       accepting states, and transitions.

    Example NFA:
    States      : {0, 1, 2}
    Alphabet    : {a, b}
    Start State : 0
    Final State : {2}

    Transitions:
    0 --a--> {0, 1}
    0 --b--> {0}
    1 --b--> {2}

    Note:
    The DFA is equivalent to the given NFA and accepts
    the same language.

    Algorithm:
    Subset Construction (Powerset Construction)
*/

#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <queue>

using namespace std;

// Structure for the NFA
struct NFA {
    int states;                                 // Number of states in the NFA
    vector<char> alphabet;                     // Input alphabet (symbols)
    map<int, map<char, set<int>>> transitions; // Transition function (state-symbol-next states)
    int startState;                            // Start state of the NFA
    set<int> acceptStates;                     // Set of accepting (final) states
};

// Structure for the DFA
struct DFA {
    set<set<int>> states;                      // DFA states (represented as sets of NFA states)
    vector<char> alphabet;                     // Input alphabet (same as NFA)
    map<set<int>, map<char, set<int>>> transitions; // DFA transition function
    set<int> startState;                       // Start state of the DFA (a set of NFA states)
    set<set<int>> acceptStates;                // Accepting states of the DFA (sets of NFA states)
};

// Function to check if a set of NFA states contains any accept state
bool containsAcceptState(const set<int>& state, const set<int>& acceptStates) {
    for (int s : state) {
        if (acceptStates.find(s) != acceptStates.end()) {
            return true; // Return true if any state in the set is an accept state
        }
    }
    return false;
}

// Function to convert an NFA to a DFA
DFA convertNFAtoDFA(const NFA& nfa) {
    DFA dfa;
    dfa.alphabet = nfa.alphabet; // Copy the input alphabet from the NFA to the DFA

    queue<set<int>> unmarkedStates; // Queue to track unmarked DFA states (BFS)
    map<set<int>, bool> visitedStates; // Track visited DFA states

    // Initial DFA state (set containing only the NFA start state)
    set<int> startSet = {nfa.startState};
    dfa.startState = startSet;

    unmarkedStates.push(startSet);     // Add the start set to the queue
    visitedStates[startSet] = true;   // Mark it as visited
    dfa.states.insert(startSet);      // Add to the DFA states

    // If the start set contains an accept state, mark it as an accept state
    if (containsAcceptState(startSet, nfa.acceptStates)) {
        dfa.acceptStates.insert(startSet);
    }

    // BFS to process each DFA state
    while (!unmarkedStates.empty()) {
        set<int> currentSet = unmarkedStates.front(); // Current DFA state
        unmarkedStates.pop();                        // Remove from the queue

        // Process each input symbol
        for (char symbol : nfa.alphabet) {
            set<int> newSet; // New DFA state (set of NFA states)

            // For each state in the current DFA state, get the transitions for the symbol
            for (int state : currentSet) {
                if (nfa.transitions.find(state) != nfa.transitions.end() &&
                    nfa.transitions.at(state).find(symbol) != nfa.transitions.at(state).end()) {
                    const set<int>& nextStates = nfa.transitions.at(state).at(symbol);
                    newSet.insert(nextStates.begin(), nextStates.end()); // Add resulting states
                }
            }

            // If the new set is not empty, add it to the DFA
            if (!newSet.empty()) {
                dfa.transitions[currentSet][symbol] = newSet; // Add the transition

                // Check if the new set has not been visited
                if (visitedStates.find(newSet) == visitedStates.end()) {
                    visitedStates[newSet] = true;        // Mark it as visited
                    dfa.states.insert(newSet);          // Add to DFA states
                    unmarkedStates.push(newSet);        // Add to the queue for processing

                    // If the new set contains an accept state, mark it as an accept state
                    if (containsAcceptState(newSet, nfa.acceptStates)) {
                        dfa.acceptStates.insert(newSet);
                    }
                }
            }
        }
    }

    return dfa; // Return the constructed DFA
}

// Function to print the DFA
void printDFA(const DFA& dfa) {
    cout << "DFA States:\n";
    for (const auto& state : dfa.states) {
        cout << "{";
        for (int s : state) {
            cout << s << " ";
        }
        cout << "} ";
    }
    cout << "\nStart State: {";
    for (int s : dfa.startState) {
        cout << s << " ";
    }
    cout << "}\n";

    cout << "Accept States:\n";
    for (const auto& state : dfa.acceptStates) {
        cout << "{";
        for (int s : state) {
            cout << s << " ";
        }
        cout << "} ";
    }
    cout << "\nTransitions:\n";
    for (const auto& [fromSet, transitions] : dfa.transitions) {
        cout << "{";
        for (int s : fromSet) {
            cout << s << " ";
        }
        cout << "} --> ";
        for (const auto& [symbol, toSet] : transitions) {
            cout << symbol << " -> {";
            for (int s : toSet) {
                cout << s << " ";
            }
            cout << "} ";
        }
        cout << "\n";
    }
}

// Example usage
int main() {
    NFA nfa;
    nfa.states = 3;                          // Number of states in the NFA
    nfa.alphabet = {'a', 'b'};               // Alphabet of the NFA
    nfa.startState = 0;                      // Start state of the NFA
    nfa.acceptStates = {2};                  // Accept states of the NFA

    // Define the transitions of the NFA
    nfa.transitions[0]['a'] = {0, 1};
    nfa.transitions[0]['b'] = {0};
    nfa.transitions[1]['b'] = {2};

    // Convert the NFA to a DFA
    DFA dfa = convertNFAtoDFA(nfa);

    // Print the resulting DFA
    printDFA(dfa);

    return 0;
}

