// tic-tac-toe 
#include <cassert>
#include <cstring>
#include <iostream>
#include <sstream>
#include <vector>
#include <array>
#include <cstdlib>
#include <ctime>
#include <climits>

using namespace std;

// thrown when set() encounters an illegal input
struct InputException { };

class State
{
public:

  // players  
  enum Players { P2 = -1, P1 = 1 };
  // edge length
  static const int  N = 3;
  // number of squares
  static const int  SIZE = N*N;
  // how pieces are displayed ... see below
  // P1, empty, P2
  static const array<char, 3> DISP;

  // initialize empty board
  // P1 to move
  State()
  {
    sq = { {} };
    to_move = P1;
    filled = 0;
  }

  // return true if board is full
  bool full() const
  {
    return filled >= SIZE;
  }
  
  // initialize state from string (P1 to move)
  // throw InputExceptiuon when you encounter
  // an error in s
  void set(const string & s)
  {
    // create input stream from string, now you can use >>, etc.
    // like for cin
    istringstream is(s);
    char c;

    to_move = P1;
    filled = 0;

    for (int y=0; y < N; ++y) {
      for (int x=0; x < N; ++x) {
        is >> c;
        if (!is) {
          throw InputException();
        }
        if (c == DISP[1+P1])
        { 
            sq[y][x] = P1; ++filled; 
        }
        else if (c == DISP[1+P2]) 
        {
            sq[y][x] = P2; ++filled; 
        }
        else
        {
            sq[y][x] = 0;
        }
      }
    }
    is >> c;
    if (is) {
      // trailing character(s)
      throw InputException();
    }
  }
  
  // print state to cout
  // format:
  //
  //  xox
  //  o-x
  //  xxo
  //  x (8)
  //
  // last line: player to move, number of filled squares
  // followed by new-line
  void print() const
  {
    cout << "\n====== TIC TAC TOE ======\n";
    cout << "  0 1 2\n"; // encabezado de columnas
    for (int y=0; y < N; ++y) {
      cout << y << " "; 
      for (int x=0; x < N; ++x) {
        cout << DISP[sq[y][x] + 1];
        if (x < N-1) cout << "|"; // separador entre celdas
      }
      cout << "\n";
      if (y < N-1) cout << "  -----\n"; // separador entre filas
    }
    cout << "=========================\n";
    cout << "Turno: " << DISP[to_move + 1]
         << "  (Casillas usadas: " << filled << ")\n\n";
  }
  

  // make move (x, y) for player to_move
  // and return true iff move is legal
  // pre-condition: x, y within range
  bool make_move(int x, int y)
  {
    assert(x >= 0 && x < N && y >= 0 && y < N);
    auto &c = sq[y][x];
    if (c) {
      return false; // already occupied
    }
    
    c = to_move;
    to_move = - to_move;
    ++filled;
    return true;
  }
  // Deshace un movimiento para que negamax pueda explorar sin copiar el tablero
  void undo_move(int x, int y)
  {
    sq[y][x] = 0;
    to_move = -to_move; 
    --filled;
  }


  // return player to move
  int get_to_move() const
  {
    return to_move;
  }
  
  int check_winner() const
  {
    // Revisar filas: si los 3 valores son iguales y no son 0, hay ganador
    for (int y = 0; y < N; ++y) {
      if (sq[y][0] != 0 && sq[y][0] == sq[y][1] && sq[y][1] == sq[y][2])
        return sq[y][0];
    }

    // Revisar columnas: mismo concepto pero en vertical
    for (int x = 0; x < N; ++x) {
      if (sq[0][x] != 0 && sq[0][x] == sq[1][x] && sq[1][x] == sq[2][x])
        return sq[0][x];
    }

    // Diagonal principal: de arriba-izquierda a abajo-derecha
    if (sq[0][0] != 0 && sq[0][0] == sq[1][1] && sq[1][1] == sq[2][2])
      return sq[0][0];

    // Diagonal secundaria: de arriba-derecha a abajo-izquierda
    if (sq[0][2] != 0 && sq[0][2] == sq[1][1] && sq[1][1] == sq[2][0])
      return sq[0][2];

    
    return 0;
  }

  
  signed char get_sq(int x, int y) const { return sq[y][x]; }

private:

  // P1 or P2 to move  
  int to_move;

  // squares (2d array)
  // stores P1,0,P2 values
  // bounds are checked in debug mode
  // and sq[y][x] = 0 works
  array<array<signed char, N>, N> sq;

  // number of non-empty squares
  int filled;           
};

// how pieces are displayed ...
// P1, empty, P2
const array<char, 3> State::DISP = {{ 'o', '-', 'x' }};

//Jugador Aleatorio 
//Junta todas las casillas vacías, elige una al azar y hace la jugada

pair<int,int> random_player(const State& st)
{
  // Guardamos todas las posiciones vacias enn un vector
  vector<pair<int,int>> empty_squares;
  for(int y = 0; y < State::N; ++y) {
    for(int x = 0; x < State::N; ++x) {
      if(st.get_sq(x, y) == 0) {
        empty_squares.emplace_back(x, y);
      }
    }
  }
  // Se elige una posición vacía al azar
  int idx = rand() % empty_squares.size();
  return empty_squares[idx];
}

// Jugador Humano
// Se le solicita que agregue las coordenadas de su jugada por consola, y se valida la entrada
pair<int,int> human_player(const State& st)
{
  int x, y;
  while (true) {
    cout << "Ingrese su movimiento (x y): ";
    if(!(cin >> x >> y)) {
      cout << "Entrada inválida. Por favor, ingrese dos enteros." << endl;
      cin.clear(); 
      cin.ignore(1000, '\n'); 
      continue;
    }
    // Verificar que las coordenadas estén dentro del tablero
     if (x < 0 || x >= State::N || y < 0 || y >= State::N) {
      cout << "Fuera del rango. Use valores entre 0 y " << State::N-1 << ".\n";
      continue;
    }

    // Verificar que la casilla no este ocupada
    if (st.get_sq(x, y) != 0) {
      cout << "Esa casilla ya está ocupada. Elija otra.\n";
      continue;
    }
    
    return {x, y}; // Valido
  }
}

//MINIMAX
int minimax(State& st, int depth, bool is_maximizing){

  int winner = st.check_winner();

  if (winner == State::P1) return 10 - depth; 
  if (winner == State::P2) return depth - 10; 
  if (st.full()) return 0;

  if(is_maximizing){
    // Turno de P1
    int best_score = INT_MIN;
    for(int y = 0; y < State::N; ++y) {
      for(int x = 0; x < State::N; ++x) {
        if(st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = minimax(st, depth + 1, false);
          st.undo_move(x, y);
          best_score = max(score, best_score);
        }
      }
    }
    return best_score;
    
  }else{
    // Turno de P2
    int best_score = INT_MAX;
    for(int y = 0; y < State::N; ++y) {
      for(int x = 0; x < State::N; ++x) {
        if(st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = minimax(st, depth + 1, true);
          st.undo_move(x, y);
          best_score = min(score, best_score);
        }
      }
    }
    return best_score;
  }
}

//Agente Minimax
pair<int,int> minimax_agent(State& st){
  int best_score = INT_MIN;
  pair<int,int> best_move = {-1, -1};
  int player = st.get_to_move();

  if(player == State::P1){
    best_score = INT_MIN;
    for(int y = 0; y < State::N; ++y) {
      for(int x = 0; x < State::N; ++x) {
        if(st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = minimax(st, 0, false);
          st.undo_move(x, y);
          if(score > best_score){
            best_score = score;
            best_move = {x, y};
          }
        }
      }
    }
  }else{
      best_score = INT_MAX;
      for(int y = 0; y < State::N; ++y) {
        for(int x = 0; x < State::N; ++x) {
          if(st.get_sq(x, y) == 0) {
            st.make_move(x, y);
            int score = minimax(st, 0, true);
            st.undo_move(x, y);
            if(score < best_score){
              best_score = score;
              best_move = {x, y};
            }
          }
        }
    }
  }
  return best_move;
}

  //NEGAMAX
  int negamax(State& st, int depth)
{
  int winner = st.check_winner();

  // Si hay ganador, perdió el jugador que tiene el turno ahora
  if (winner != 0) return depth - 10;
  if (st.full()) return 0; // empate

  int best = INT_MIN;
  for (int y = 0; y < State::N; ++y) {
    for (int x = 0; x < State::N; ++x) {
      if (st.get_sq(x, y) == 0) {
        st.make_move(x, y);
        // Negamos el resultado, lo bueno para el oponente es malo para nosotros
        int score = -negamax(st, depth + 1);
        st.undo_move(x, y);
        best = max(best, score);
      }
    }
  }
  return best;
}

// Agente Negamax
pair<int,int> negamax_agent(State& st)
{
  int best_score = INT_MIN;
  pair<int,int> best_move = {-1, -1};

  for (int y = 0; y < State::N; ++y) {
    for (int x = 0; x < State::N; ++x) {
      if (st.get_sq(x, y) == 0) {
        st.make_move(x, y);
        // Negamos porque negamax devuelve el valor para quien acaba de mover
        int score = -negamax(st, 0);
        st.undo_move(x, y);
        if (score > best_score) {
          best_score = score;
          best_move = {x, y};
        }
      }
    }
  }
  return best_move;
}

//ALPHABETA
int alphabeta(State& st, int depth, int alpha, int beta, bool maximizing){
  int winner = st.check_winner();

  if (winner == State::P1) return 10 - depth; 
  if (winner == State::P2) return depth - 10; 
  if (st.full()) return 0;

  if(maximizing){
    //Tueno de P1
    int best_score = INT_MIN;
    for(int y = 0; y < State::N; ++y) {
      for(int x = 0; x < State::N; ++x) {
        if(st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = alphabeta(st, depth + 1, alpha, beta, false);
          st.undo_move(x, y);
          best_score = max(score, best_score);
          alpha = max(alpha, score);
          if(beta <= alpha) goto done_max; // P1 no va a elegir este camino, cortamos
        }
      }
    }
    done_max:
    return best_score;
  }else{
    int best = INT_MAX;
    for (int y = 0; y < State::N; ++y) {
      for (int x = 0; x < State::N; ++x) {
        if (st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = alphabeta(st, depth + 1, alpha, beta, true);
          st.undo_move(x, y);
          best = min(best, score);
          beta = min(beta, best); // actualizamos lo mejor que P2 puede garantizar
          // Si beta <= alpha, P1 nunca va a elegir este camino, cortamos
          if (beta <= alpha) goto done_min;
        }
      }
    }
    done_min:
    return best;
  }
}

//Agente AlphaBeta
pair<int,int> alphabeta_agent(State& st){
  int best_score = INT_MIN;
  pair<int,int> best_move = {-1, -1};
  int player = st.get_to_move();

  //Iniciamos alpha en el peor caso para P1
   if (player == State::P1) {
    best_score = INT_MIN;
    for (int y = 0; y < State::N; ++y) {
      for (int x = 0; x < State::N; ++x) {
        if (st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = alphabeta(st, 0, INT_MIN, INT_MAX, false);
          st.undo_move(x, y);
          if (score > best_score) { best_score = score; best_move = {x, y}; }
        }
      }
    }
  } else {
    best_score = INT_MAX;
    for (int y = 0; y < State::N; ++y) {
      for (int x = 0; x < State::N; ++x) {
        if (st.get_sq(x, y) == 0) {
          st.make_move(x, y);
          int score = alphabeta(st, 0, INT_MIN, INT_MAX, true);
          st.undo_move(x, y);
          if (score < best_score) { best_score = score; best_move = {x, y}; }
        }
      }
    }
  }
  return best_move;
}


// Seleccion de Agente
int select_agent(const string& name){
  int option;
  cout << "Selecciona un agente para " << name << ":\n";
  cout << "  1 - Jugador Humano\n";
  cout << "  2 - Jugador Aleatorio\n";
  cout << "  3 - Agente Minimax\n";
  cout << "  4 - Agente Negamax\n";
  cout << "  5 - Agente AlphaBeta\n";
  cout << "Elige (1-5): ";
  while (!(cin >> option) || option < 1 || option > 5) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Opción inválida. Elige entre 1 y 5: ";
  }
  return option;
}


int main()
{
  srand(time(0)); // Semilla para el jugador aleatorio

  cout << "=== TIC TAC TOE ===\n";

  int p1_option = select_agent("P1 (X)");
  int p2_option = select_agent("P2 (O)");

  State st;
  st.print();

  while (!st.full())
  {
    pair<int,int> move;

    int turn = st.get_to_move();
    int current_agent = (turn == State::P1) ? p1_option : p2_option;

    if (current_agent == 1) {
      move = human_player(st);

    } else if (current_agent == 2) {
      move = random_player(st);
      cout << "Jugador aleatorio escogió: " << move.first << " " << move.second << "\n";

    } else if (current_agent == 3) {
      // Minimax prueba todos los caminos posibles
      move = minimax_agent(st);
      cout << "Agente Minimax escogió: " << move.first << " " << move.second << "\n";

    } else if (current_agent == 4) {
      // Negamax hace lo mismo que minimax pero con código más simple
      move = negamax_agent(st);
      cout << "Agente Negamax escogió: " << move.first << " " << move.second << "\n";

    } else {
      // AlphaBeta hace lo mismo que minimax pero más rápido saltándose ramas inútiles
      move = alphabeta_agent(st);
      cout << "Agente AlphaBeta escogió: " << move.first << " " << move.second << "\n";
    }

    st.make_move(move.first, move.second); 
    st.print();                            

    // Verificar si el último movimiento generó un ganador
    int winner = st.check_winner();
    if (winner != 0) {
      cout << "¡Jugador " << State::DISP[winner + 1] << " gana!\n";
      return 0;
    }
  }

  cout << "Empate, el tablero está lleno.\n";
  return 0;
  /*std::vector<string> boards
  {
    "--- \
     --- \
     ---", // x draws with (0,0)

    "--- \
     -o- \
     ---", // x draws with (0,0)

    "--- \
     --o \
     ---", // x draws with (0,1)

    "-oo \
     ooo \
     ooo", // a player already won
  
    "xox \
     oxo \
     oxo", // draw

    "--o \
     -oo \
     ---", // x loses

    "oxo \
     xx- \
     oox", // x wins with (2,1)

    "-xo \
     oox \
     xoo", // x draws with (0,0)

    "--- \
     -x- \
     ---"  // x wins with (0,0)
  };

  for (const string & s : boards) {
    // construct state from string
    // also catch exception and print
    // error message
    try {
      State st;
      st.set(s);
      cout<<"Before move"<<endl;
      st.print();
      cout<<"After move. Status: "<<st.make_move(0,0)<<endl;
      st.print();
      cout<<"==============================="<<endl;
      cout << endl;
    }
    catch (InputException & e) {
      cerr << "corrupt input: " << s << endl;
    }
  }*/
}