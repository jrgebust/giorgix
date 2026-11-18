#include <iostream>
#include <iterator>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <ctime>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <forward_list>
#include <list>
#include <cassert>
#include "gamestate.h"
#include "board.h"
#include "piece.h"
#include "square.h"
#include "move.h"	

using namespace std;

struct transTableEntry {
	unsigned int lock;
	int alpha;
	int beta;
	int depth;
	int eval;
	bool valid;
};

class Compare {
	public:
    bool operator()(Move* m1, Move* m2) { return m1->getEval() >= m2->getEval(); }
};

bool MyDataSortPredicate(unsigned int m1, unsigned int m2) {
  return (m1>>16) > (m2>>16);
}

bool TopOptionsSortPredicate(Option*& o1, Option*& o2) {
  return o1->eval < o2->eval;
}

int bestEval;
unsigned int GameState::keybitstrings[1000];
unsigned int GameState::lockbitstrings[1000];
unordered_map <unsigned int, transTableEntry> transtable;
typedef pair <unsigned int, int> int_pair;
typedef pair <unsigned int, transTableEntry> tentry_pair;

struct Stats{
	int totalnodes;
	int illegalnodes;
	int leafnodes;
	int terminalnodes;
	int cutoffs;
	int transpositions;
	int quiescenodes;

	Stats();
	void update(Stats &stats);
};

Stats::Stats() {
	totalnodes = 0;
	illegalnodes = 0;
	leafnodes = 0;
	terminalnodes = 0;
	cutoffs = 0;
	transpositions = 0;
	quiescenodes = 0;
}

void Stats::update(Stats &stats) {
	totalnodes = stats.totalnodes;
	illegalnodes = stats.illegalnodes;
	leafnodes = stats.leafnodes;
	terminalnodes = stats.terminalnodes;
	cutoffs = stats.cutoffs;
	transpositions = stats.transpositions;
	quiescenodes = stats.quiescenodes;
}

GameState::GameState() {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(COLOR_WHITE);
	squareEnPassant = NULL;
	//transtable.rehash(256000000);
}

GameState::GameState(Color turn) {
	setBoard(new Board());
	getBoard()->setInitialPosition();
	setTurn(turn);
	squareEnPassant = NULL;
	//transtable.rehash(256000000);
}

void GameState::copyObj(const GameState& gSource) {
	/* TODO: is this algorithm better than copying each square and each piece? */

	const Board* srcBoard = gSource.getBoard(); 	
	setBoard(new Board());
    
	Board* dstBoard = getBoard();

	setTurn(gSource.getTurn());
	
	const auto& whitePieces = srcBoard->getPieces(COLOR_WHITE);
	const auto& blackPieces = srcBoard->getPieces(COLOR_BLACK);

	auto copyPieces = [&](const auto& pieces) {
        for (const auto& p : pieces) {
            Square* s = p->getSquare();

            int x = s->getX();
            int y = s->getY();

            Piece* newPiece = nullptr;

            switch (p->getType()) {
                case TYPE_PAWN:
                    newPiece = &dstBoard->createPiece<Pawn>(x, y, p->getColor());
                    break;
                case TYPE_BISHOP:
                    newPiece = &dstBoard->createPiece<Bishop>(x, y, p->getColor());
                    break;
                case TYPE_KNIGHT:
                    newPiece = &dstBoard->createPiece<Knight>(x, y, p->getColor());
                    break;
                case TYPE_ROOK:
                    newPiece = &dstBoard->createPiece<Rook>(x, y, p->getColor());
                    break;
                case TYPE_QUEEN:
                    newPiece = &dstBoard->createPiece<Queen>(x, y, p->getColor());
                    break;
                case TYPE_KING: {
                    King& king = dstBoard->createPiece<King>(x, y, p->getColor());
                    dstBoard->setKing(p->getColor(), king);
                    newPiece = &king;
                    break;
                }
            }

            if (newPiece)
                newPiece->setMoves(p->getMoves());
        }
    };

	copyPieces(whitePieces);
	copyPieces(blackPieces);
	
	if(gSource.squareEnPassant) {
		int x = gSource.squareEnPassant->getX();
		int y = gSource.squareEnPassant->getY();
		setSquareEnPassant(dstBoard->getSquare(x, y));
	} else {
		setSquareEnPassant(nullptr);	
	}

	getBoard()->setEval(srcBoard->getEval());

	assert(dstBoard->getKing(COLOR_WHITE) != nullptr);
	assert(dstBoard->getKing(COLOR_BLACK) != nullptr);
}

GameState::GameState(const GameState& gSource) : board(new Board()) {
	board->setGameState(*this);
	copyObj(gSource);
}

GameState& GameState::operator= (const GameState& gSource) {
	copyObj(gSource);
	return *this;
}

GameState::~GameState() {
	delete board;
}

Board* GameState::getBoard() {
	return board;
}

const Board* GameState::getBoard() const {
	return board;
}

void GameState::setBoard(Board* board) {
	if(this->board == board)
        return;

	if(this->board)
		delete this->board;
	this->board = board;
	if(this->board)
		board->setGameState(*this);
}

Color GameState::getTurn() const {
	return turn;
}

Color GameState::getOppTurn() const {
	return (turn == COLOR_WHITE) ? COLOR_BLACK : COLOR_WHITE;
}

void GameState::setTurn(Color turn) {
	this->turn = turn;
}

void GameState::addPastMoves(string move) {
	pastMoves.push_back(move);
}

void GameState::removePastMoves(string move) {
	pastMoves.remove(move);
}

void GameState::removePastMoves() {
	pastMoves.pop_back();
}

list<string>* GameState::getPastMoves() {
	return &pastMoves;
}

void GameState::addMoveOptions(unsigned int move) {
	moveOptions.push_back(move);
}

void GameState::removeMoveOptions(unsigned int move) {
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++)
		if(*I == move) {
			moveOptions.erase(I);
			break;
		}
}

vector<unsigned int>* GameState::getMoveOptions() {
	return &moveOptions;
}

void GameState::displayBoard() {
	getBoard()->display();
}

void GameState::displayPastMoves() {
	cout << "#PastMoves=[ ";
	for(auto I = pastMoves.begin(); I != pastMoves.end(); I++) {
		string s = *I;
		cout << s << " "; 
	}
	cout << "]" << endl;
}

void GameState::displayMoveOptions() {
	cout << "#MoveOptions=[ ";
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++) {
		Move m(getBoard(), (*I));
		cout << m.getString() << " ";
	}
	cout << "]" << endl;
}

string GameState::getFEN() {
	stringstream fen;
	for(int j=MAX_HEIGHT-1;j>=0;j--) {
		int emptySquares=0;
		for(int i=0;i<MAX_WIDTH;i++) {
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if(p == NULL)
				emptySquares++;
			else {
				if(emptySquares)
					fen << emptySquares;
				emptySquares = 0;
				fen << p->getFENString();
			}
		}
		if(emptySquares)
			fen << emptySquares;
		if(j)
			fen << "/";
	}
	
	fen << " ";
	fen << (getTurn() == COLOR_WHITE ? "w" : "b");
	fen << " ";
	if(getShortCastle(COLOR_WHITE))
		fen << "K";
	if(getLongCastle(COLOR_WHITE))
		fen << "Q";
	if(getShortCastle(COLOR_BLACK))
		fen << "k";
	if(getLongCastle(COLOR_BLACK))
		fen << "q";
	fen << " ";	
	Square *s = NULL;
    if(s != NULL)
		fen << s->getString();	
	else
		fen << "-";
	
	//TODO: halfmoves and fullmoves

	return fen.str();
}

Square* GameState::getSquareEnPassant() {
	return squareEnPassant;
}

void GameState::setSquareEnPassant(Square* square) {
	squareEnPassant = square;
}

bool GameState::isLegal(Move* move) {
	/* We do not call this one frequently so it is fine to
	 * compare strings and go through all the list */
	//displayMoveOptions();
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++) {
		Move m(getBoard(), (*I));
		if (m.getString() == move->getString()) return true;
	}

	return false;
}

void GameState::updateOtherStuff(Move* move) {
	Piece* pieceMoved = move->getNewSquare()->getPiece();

	if(pieceMoved && pieceMoved->getType() == TYPE_PAWN) {
		int oldy = move->getOldSquare()->getY();
		int newy =  move->getNewSquare()->getY();

		/* if it is a long pawn move, update square en passant */
		if(abs((oldy - newy)) == 2) {
			int x =  move->getOldSquare()->getX();
			Color color = pieceMoved->getColor();
			setSquareEnPassant(getBoard()->getSquare(x,
				color == COLOR_WHITE ? (oldy + 1) : (oldy - 1)));
			return;
		}
	}
	setSquareEnPassant(nullptr);
}

int GameState::getNumberOptions() {
	return 0;
	//moveOptions.size();
}

void GameState::orderQuiesceList() {
	unsigned int val;

	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++) {
		Move move(getBoard(), (*I));
		Move *m = &move;

		if(m->getNewSquare()->getPiece() || (m->getOldSquare()->getPiece()->getType() == TYPE_PAWN && getSquareEnPassant() == m->getNewSquare())) {

			val = 32000;

			Piece* me = m->getOldSquare()->getPiece();
			Piece* captured = m->getNewSquare()->getPiece();
			GameState* g = m->getOldSquare()->getBoard()->getGameState();

			vector<Piece*>* oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
			vector<Piece*>* newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
			vector<Piece*>* myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
			vector<Piece*>* myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

			me->removeAttackedSquares(m->getNewSquare());

			/* give captures importance... too good to be true so we
			* need to check if this is real
			*/
			if(captured)
				val+= captured->getAbsoluteValue() + 30;
			else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
				val+= 130;

			/* if I am being attacked  I should give this one importance
			* as I can probably get out of the way and save material.
			*/
			if(!oldAttackingPieces->empty()) {
				Piece* minPiece = m->getOldSquare()->getMinAttackingPiece(g->getOppTurn());
				if(myOldGuards->empty()) {
					val+= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			/* If I will be attacked on next move better dont go there
			* and it should be a bad move so we dont care about more
			* combinations, right?
			*/
			if(!newAttackingPieces->empty()) {
				Piece* minPiece = m->getNewSquare()->getMinAttackingPiece(g->getOppTurn());
				Piece* minGuard = m->getNewSquare()->getMinAttackingPiece(g->getTurn());
				if(myNewGuards->empty()){
					val-= me->getAbsoluteValue();
				}
				else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) {
					val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
				else if((minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) && (minGuard->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
					val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
				}
			}

			me->addAttackedSquares(m->getNewSquare());

			*I|=(val << 16);

		}
	}

	sort(moveOptions.begin(), moveOptions.end(), MyDataSortPredicate);

	//moveOptions.sort(MyDataSortPredicate);
}

void GameState::orderList(unordered_map<unsigned int,int>* hisheuristics) {
	unsigned int val;
	
	for(auto I = moveOptions.begin(); I != moveOptions.end(); I++) {
		Move move(getBoard(), (*I));
		Move *m = &move;
		val = 32000;
		if ((((*I)&0xFFFF0000)>>16) >= 42000) {
			val+= 20;
		}

		if(hisheuristics) {
			unordered_map<unsigned int,int>::iterator hi;
			unsigned int hash = m->getHash();
			hi = hisheuristics->find(hash);
			if(hi != hisheuristics->end()) {
				val+= hi->second;
				//if(hi->second > 1) cout << "hisheuristics.value=" << hi->second << endl;
			}
		}
		
		Piece* me = m->getOldSquare()->getPiece();
		Piece* captured = m->getNewSquare()->getPiece();
		GameState* g = m->getOldSquare()->getBoard()->getGameState();

		vector<Piece*>* oldAttackingPieces = m->getOldSquare()->getAttackingPieces(g->getOppTurn());
		vector<Piece*>* newAttackingPieces = m->getNewSquare()->getAttackingPieces(g->getOppTurn());
		vector<Piece*>* myOldGuards = m->getOldSquare()->getAttackingPieces(g->getTurn());
		vector<Piece*>* myNewGuards = m->getNewSquare()->getAttackingPieces(g->getTurn());

		me->removeAttackedSquares(m->getNewSquare());

		/* give captures importance... too good to be true so we
		 * need to check if this is real
		 */
		if(captured)
			val+= captured->getAbsoluteValue() + 30;
		else if (me->getType() == TYPE_PAWN && m->getNewSquare() == g->getSquareEnPassant())
			val+= 130;

		/* if I am being attacked  I should give this one importance
		 * as I can probably get out of the way and save material.
		 */
		if(!oldAttackingPieces->empty()) {
			Piece* minPiece = m->getOldSquare()->getMinAttackingPiece(g->getOppTurn());
			if(myOldGuards->empty()) {
				val+= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val+= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		/* If I will be attacked on next move better dont go there
		 * and it should be a bad move so we dont care about more
		 * combinations, right?
		 */
		if(!newAttackingPieces->empty()) {
			Piece* minPiece = m->getNewSquare()->getMinAttackingPiece(g->getOppTurn());
			Piece* minGuard = m->getNewSquare()->getMinAttackingPiece(g->getTurn());
			if(myNewGuards->empty()){
				val-= me->getAbsoluteValue();
			}
			else if(me->getAbsoluteValue() > minPiece->getAbsoluteValue()) { 
				val-= me->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
			else if((minPiece->getAbsoluteValue() < me->getAbsoluteValue() + minGuard->getAbsoluteValue()) && (minGuard->getAbsoluteValue() < minPiece->getAbsoluteValue())) {
				val-= me->getAbsoluteValue() + minGuard->getAbsoluteValue() - minPiece->getAbsoluteValue();
			}
		}

		if(!me->getMoves() && me->getType()!= TYPE_PAWN && me->getType()!= TYPE_KING) {
			val+=30;
		}

		val+= me->getPond(m->getNewSquare()->getX(), m->getNewSquare()->getY());

		me->addAttackedSquares(m->getNewSquare());

		/*Move* move = new Move(g->getBoard(), m->getString());
		makeBlindMove(move);
		calculatePartialOptions(move);
		vector<Square*>::iterator sqi;
		vector<Square*>* aSquares = me->getAttackedSquares();
		for(sqi = aSquares->begin(); sqi != aSquares->end(); sqi++) {
			Square* s = *sqi;
			if(getBoard()->getKing(getTurn()) == s->getPiece())
				val+= 1000; 
		}
		undoMove(move);
		calculatePartialOptions(move);*/
		if(val > 0xFFFF) {
			val = 0xFFFF;
			cout << "#overflow!!!" << endl;
		}
		
		*I &= 0x0000FFFF;
		*I |= (val << 16);

		//cout << "move=" << m->getString() << ", eval=" << val << endl;
		//m->setEval(val);
	}

	sort(moveOptions.begin(), moveOptions.end(), MyDataSortPredicate);
	//moveOptions.sort(MyDataSortPredicate);
}

MoveNode GameState::getAlphaBeta(GameState* gameState, int depth, int alpha, int beta, forward_list<Option*>* topOptions, int topdepth, unordered_map<unsigned int,transTableEntry>* transTable, unordered_map<unsigned int,int>* hisheuristics, Stats* stats) {
	vector<unsigned int> sortedList;
	vector<Piece*>* attackingPieces;
	MoveNode node, analyzedNode;
	transTableEntry entry;
	unsigned int hash, lock;
	Piece* king;
	
	node.move = 0;

	/* increment total node count */
	stats->totalnodes++;

	/* prepare king to see if it is an invalid move */
	king = gameState->getBoard()->getKing(gameState->getOppTurn());
	attackingPieces = king->getSquare()->getAttackingPieces(gameState->getTurn());
	
	/* check illegal moves since we are doing Raw Options */
	if(!attackingPieces->empty()) {
		node.valid = false;
		stats->illegalnodes++;
		node.eval = alpha;
		return node;
	}

	/* order the vector to help the algorithm do better cut-offs, we
	 * need to make a copy on sortedList so that deeper depths search can
	 * continue modifying the original moveOptions list
	 */
// 	if(depth == topdepth) {
// 		cout << "before, ";
// 		gameState->displayMoveOptions();
// 	}
 	gameState->orderList(hisheuristics);
// 	if(depth==topdepth && depth == 4) {
// 		for(auto I = gameState->moveOptions.begin(); I != gameState->moveOptions.end(); I++) {
// 			Move m(gameState->getBoard(), (*I));
// 			cout << "Move=" << m.getString() << ", eval=" << ((signed int)(*I >> 16)-32000) << endl;
// 		}
// 	}
 	sortedList = gameState->moveOptions;

	/* everything deeper than 0 we can just return since we will do
	 * quiescence search instead
	 */
	if(depth < 0) {
		node.valid = true;
		node.eval = alpha;
		return node;
	}

	/* get into the alpha-beta base algorithm */
		bool anyvalid = false;
		for(auto I = sortedList.begin(); I != sortedList.end(); I++) {
			Move m(gameState->getBoard(), (*I));
			Move* move = &m;

			//cout << "depth=" << depth << ", move=" << move->getString() << endl;

			gameState->makeBlindMove(move);
			gameState->calculatePartialOptions(move);

			gameState->calculateHashKey();
			hash = gameState->getHashKey() ^ keybitstrings[900+(depth+1)];
			gameState->calculateHashLock();
			lock = gameState->getHashLock() ^ lockbitstrings[900+(depth+1)];
			unordered_map<unsigned int,transTableEntry>::iterator hi = transTable->end();
			hi = transTable->find(hash);
			if(hi != transTable->end() && ((*hi).second).lock == lock && ((*hi).second).depth == depth && ((*hi).second).beta >= beta && ((*hi).second).alpha <= alpha) {
				analyzedNode.eval = ((*hi).second).eval;
				analyzedNode.valid = ((*hi).second).valid;
				stats->transpositions++;
			}
			else {
				analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);

				entry.eval = analyzedNode.eval;
				entry.lock = lock;
				entry.depth = depth;
				entry.beta = beta;
				entry.alpha = alpha;
				entry.valid = analyzedNode.valid;
				transTable->insert(tentry_pair(hash, entry));
			}
			/*if(hi != transTable->end() && ((*hi).second).lock == lock && ((*hi).second).depth == depth && ((*hi).second).beta == beta && ((*hi).second).alpha == alpha) {
				int teval = ((*hi).second).eval;
				int tvalid = ((*hi).second).valid;
				int tdepth = ((*hi).second).depth;
				stats->transpositions++;

				analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);

				if(teval != analyzedNode.eval || tvalid != analyzedNode.valid) {
					cout << move->getString() << ", eval=" << teval << "," << analyzedNode.eval << ", valid=" << tvalid << "," << analyzedNode.valid << " hash=" << hash << " lock=" << lock << " depth=" << tdepth << "," << depth << endl;
				}
			}
			else {
				analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);

				entry.eval = analyzedNode.eval;
				entry.lock = lock;
				entry.depth = depth;
				entry.beta = beta;
				entry.alpha = alpha;
				entry.valid = analyzedNode.valid;
				transTable->insert(tentry_pair(hash, entry));
			}*/

			/*if((alpha > -(MAX_EVAL+1000)) && depth == topdepth && depth != 0) {
				analyzedNode = getAlphaBeta(gameState, (depth-1), -alpha-1, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);
				if((-analyzedNode.eval > alpha && analyzedNode.valid)) {
					cout << "eval=" << -analyzedNode.eval << ", alpha=" << alpha << ", node.move=" << analyzedNode.move << ", valid=" << analyzedNode.valid << endl;
					//cout << "doing it again..." << endl;
					analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);
					//cout << "eval=" << -analyzedNode.eval << endl;
				}
			}
			else {
				analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);
			}*/

			/*analyzedNode = getAlphaBeta(gameState, (depth-1), -beta, -alpha, topOptions, topdepth, transTable, hisheuristics, stats);*/
			
			gameState->undoMove(move);
			gameState->calculatePartialOptions(move);
			
			if(analyzedNode.valid) {
				anyvalid = true;
				/* base case */
				if(depth == 0) {
					/*gameState->getBoard()->calculateEval();
					node.eval = gameState->getBoard()->getEval();*/
					node.eval = getQuiesce(gameState, alpha, beta, stats);
					//cout << "quiesce_eval=" << node.eval << endl;
					node.move = 0;
					node.valid = true;
					stats->leafnodes++;
					return node;
				}
			}
			
			if((-analyzedNode.eval) > alpha && analyzedNode.valid) {

				if(depth==topdepth)
				{
					Option* o = new Option();
					if(!analyzedNode.moveString.empty())
						o->path = analyzedNode.moveString;
					o->path.push_front(move->getString());
					o->eval = -analyzedNode.eval;
					topOptions->push_front(o);
					cout << " [ ";
					for(auto I = o->path.begin(); I != o->path.end(); I++)
						cout << (*I) << " ";
					cout << "] " << -analyzedNode.eval << endl;
				}

				node.move = (*I);
				node.moveString.clear();
				if(analyzedNode.move)
					node.moveString = analyzedNode.moveString;
				node.moveString.push_front(move->getString());
				alpha = -analyzedNode.eval;

				if(alpha >= beta) {
					stats->cutoffs++;
					unordered_map<unsigned int,int>::iterator hi;
					unsigned int hash = move->getHash();
					int count;
					hi = hisheuristics->find(hash);
					if(hi != hisheuristics->end()) {
						count = hi->second + 1;
						if ((alpha-beta) > 300)
							count+= 30;
						hisheuristics->erase(hash);
						hisheuristics->insert(int_pair(hash, count));
					}
					else {
						count = 1;
						if ((alpha-beta) > 300)
							count+= 20;
						hisheuristics->insert(int_pair(hash, count));
					}
					
					break;
				}
			}
		}
		
		if(!anyvalid) {
			/* validate terminal node (checkmate or draw) */
			Piece* king = gameState->getBoard()->getKing(gameState->getTurn());
			if(!king->getSquare()->getAttackingPieces(gameState->getOppTurn())->empty()) {
				node.eval = -(MAX_EVAL+depth);
				stats->terminalnodes++;
				node.move = 0;
				node.valid = true;
				return node;
			}
			else {
				cout << "#this case!!! " << endl;
				node.eval = 0;
				stats->terminalnodes++;
				node.move = 0;
				node.valid = true;
				return node;
			}
		}
	
		node.eval = alpha;
		node.valid = true;
		return node;
}

int GameState::getQuiesce(GameState* gameState, int alpha, int beta, Stats* stats) {
	vector<unsigned int> sortedList;
	Move* move = NULL;

	gameState->getBoard()->calculateEval();
	int stand_pat = gameState->getBoard()->getEval();

	stats->quiescenodes++;

	if(stand_pat >= beta)
		return beta;
	if(stand_pat > alpha)
		alpha = stand_pat;

	gameState->orderQuiesceList();

	/*if(gameState->getPastMoves()->size() > 6) {
		return stand_pat;
	}*/

	/*if (gameState->getPastMoves()->size() == 4) {
		bool one = false;
		
		for(auto I = gameState->moveOptions.begin(); I != gameState->moveOptions.end(); I++) {
			Move m(gameState->getBoard(), (*I));
			if(m.getNewSquare()->getPiece() || (m.getOldSquare()->getPiece()->getType() == TYPE_PAWN && gameState->getSquareEnPassant() == m.getNewSquare())) {
				if(!one) {
					cout << "Quiesce!" << endl;
					one = true;
				}
				cout << "Move=" << m.getString() << ", eval=" << (((signed int)(*I >> 16))-32000) << endl;
			}
		}
	}*/
	//cout << "after, ";
	//gameState->displayMoveOptions();

	
	sortedList = gameState->moveOptions;

	//int count = 0;
	for(auto I = sortedList.begin(); I != sortedList.end(); I++) {
		Move m(gameState->getBoard(), (*I));
		move = &m;
		if(move->getNewSquare()->getPiece() || (move->getOldSquare()->getPiece()->getType() == TYPE_PAWN && gameState->getSquareEnPassant() == move->getNewSquare())) {
			//cout << "Trying move " << move->getString() << endl;
			/*do we need this?
			count++;

			if(count == 2) return alpha; */

			if(move->getNewSquare()->getPiece()) {
				if(stand_pat + move->getNewSquare()->getPiece()->getAbsoluteValue() + 200 < alpha) {
					return alpha;
				}
			}
			else if (move->getOldSquare()->getPiece()->getType() == TYPE_PAWN && gameState->getSquareEnPassant() == move->getNewSquare()) {
				if(stand_pat + 300 < alpha) {
					return alpha;
				}
			}
					
			gameState->makeBlindMove(move);
			gameState->calculatePartialOptions(move);

			// Check whether the player who just moved left their own king in check.
			Piece* king = gameState->getBoard()->getKing(gameState->getOppTurn());
			bool illegal = !king->getSquare()->getAttackingPieces(gameState->getTurn())->empty();

			if (illegal) {
				gameState->undoMove(move);
				gameState->calculatePartialOptions(move);

				stats->illegalnodes++;
				continue;
			}

			int score = -getQuiesce(gameState, -beta, -alpha, stats);

			gameState->undoMove(move);
			gameState->calculatePartialOptions(move);

			if(score >= beta) {
				return beta;
			}
			if(score > alpha)
				alpha = score;
		}
	}
	return alpha;
}

unsigned int GameState::makeBestMove() {
	int depth = 5;
	forward_list<Option*> topOptions;
	Stats totalstats;
	MoveNode node;
	unsigned int best;
	clock_t t1, t2;
	unordered_map <unsigned int,int> hisheuristics;
	double elapsed = 0;

	int oldeval;
	int aspiration = 20;

	for(int d = 1; d <= depth; d++){

		GameState testGame = *this;
		GameState* pTestGame = &testGame;

		pTestGame->calculateOptions();
		
		topOptions.clear();

		Stats stats;
		
		if (d > 1) {
			for(auto I = pTestGame->moveOptions.begin(); I != pTestGame->moveOptions.end(); I++) {
				if(*I == (best & 0x0000FFFF)) {
					*I|= (42000 << 16);
				}
			}
		}

		t1 = clock();

		if(d <= 1) {
			node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
		}
		else {
			node = getAlphaBeta(pTestGame, d, oldeval-aspiration, oldeval+aspiration, &topOptions, d, &transtable, &hisheuristics, &stats);
			if((node.eval > oldeval+aspiration)) {
				cout << "#recalculating" << endl;
				testGame = *this;
				pTestGame = &testGame;
				pTestGame->calculateOptions();
				topOptions.clear();
				if (d > 1) {
					for(auto I = pTestGame->moveOptions.begin(); I != pTestGame->moveOptions.end(); I++) {
						if(*I == (best & 0x0000FFFF)) {
							*I|= (42000 << 16);
						}
					}
				}
				node = getAlphaBeta(pTestGame, d, oldeval-aspiration, MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				if((node.eval < oldeval-aspiration) || (!node.move)) {
					cout << "#recalculating" << endl;
					testGame = *this;
					pTestGame = &testGame;
					pTestGame->calculateOptions();
					topOptions.clear();
					if (d > 1) {
						for(auto I = pTestGame->moveOptions.begin(); I != pTestGame->moveOptions.end(); I++) {
							if(*I == (best & 0x0000FFFF)) {
								*I|= (42000 << 16);
							}
						}
					}
					node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				}
			}
			else if((node.eval < oldeval-aspiration) || (!node.move)) {
				cout << "#recalculating" << endl;
				testGame = *this;
				pTestGame = &testGame;
				pTestGame->calculateOptions();
				topOptions.clear();
				if (d > 1) {
					for(auto I = pTestGame->moveOptions.begin(); I != pTestGame->moveOptions.end(); I++) {
						if(*I == (best & 0x0000FFFF)) {
							*I|= (42000 << 16);
						}
					}
				}
				node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), oldeval+aspiration, &topOptions, d, &transtable, &hisheuristics, &stats);
				if((node.eval > oldeval+aspiration) || (!node.move)) {
					cout << "#recalculating" << endl;
					testGame = *this;
					pTestGame = &testGame;
					pTestGame->calculateOptions();
					topOptions.clear();
					if (d > 1) {
						for(auto I = pTestGame->moveOptions.begin(); I != pTestGame->moveOptions.end(); I++) {
							if(*I == (best & 0x0000FFFF)) {
								*I|= (42000 << 16);
							}
						}
					}
					node = getAlphaBeta(pTestGame, d, -(MAX_EVAL+1000), MAX_EVAL+1000, &topOptions, d, &transtable, &hisheuristics, &stats);
				}
			}
		}

		oldeval = node.eval;

		t2 = clock();

		elapsed+= ((double)t2-(double)t1)/(CLOCKS_PER_SEC);

		if(!node.move)
			return 0;

		Move m(pTestGame->getBoard(), node.move); 
		best = node.move;
		totalstats.update(stats);

		cout << "#depth=" << d << ", move=" << m.getString() << ", eval=" << oldeval << ", nodes=" << stats.totalnodes << endl;
	}
	
	topOptions.sort(TopOptionsSortPredicate);

	Option* o;
	Move bestMove(getBoard(), best);
	forward_list<string> path;
	for(auto I = topOptions.begin(); I != topOptions.end(); I++) {
		o = *I;
		if(o->path.front() == bestMove.getString()) {
			path = o->path;
			break;
		}
	}
	topOptions.remove(o);

	o = new Option();
	o->eval = node.eval;
	o->path = path;
	topOptions.push_front(o);

	cout << "#PV = [ ";
	forward_list<string> spath = topOptions.front()->path;
	for(auto I = spath.begin(); I != spath.end(); I++) {
			string s = *I;
			cout << s << " ";
		}
	cout << "]" << endl;

	//cout << "options=" << moveOptions.size() << endl;
	cout << "#total nodes=" << totalstats.totalnodes << endl;
	cout << "#illegal nodes=" << totalstats.illegalnodes << endl;
	cout << "#terminal nodes=" << totalstats.terminalnodes << endl;
	cout << "#leaf nodes=" << totalstats.leafnodes << endl;
	cout << "#quiesce nodes=" << totalstats.quiescenodes << endl;
	cout << "#cut-offs=" << totalstats.cutoffs << endl;
	cout << "#transpositions=" << totalstats.transpositions << endl;
	cout << "#time elapsed=" << elapsed*1000 << "msecs" << endl;
	cout << "#knods/s=" << (int)(totalstats.totalnodes)/(elapsed*1000) << endl;
	
	
	int c = 0;
	for(auto I = topOptions.begin(); I != topOptions.end(); I++) {
		Option* o = *I;
		cout << "5 " << o->eval << " 0 0 ";
		for(auto J = o->path.begin(); J != o->path.end(); J++) {
			string s = *J;
			cout << s << " ";
		}
		cout << endl;
		c++;
	}

	if(!best) {
		 return 0;
	}

	Move m(getBoard(), best);
	
	makeMove(&m);

	return best;
}

int GameState::makeMove(Move* move) {

	if(!move->getOldSquare())
		return -1;
	
	if(!move->getOldSquare()->getPiece())
		return -1;

	if(move->getOldSquare()->getPiece()->getColor() != getTurn())
		return -1;

	/* validate move */
	if(!isLegal(move))
		return -1;

	/* add move to history */
	addPastMoves(move->getString());

	/* make move */
	move->makeMove();

	/* update other stuff like castle, en_passant, etc */
	updateOtherStuff(move);
	
	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return 0;
}

int GameState::undoMove(Move* move) {

	/* remove move(last) from history */
	removePastMoves();

	/* undo move */
	move->undoMove();

	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}
	
	return 0;
}

int GameState::makeBlindMove(Move* move) {

	/* add move to history */
	addPastMoves(move->getString());

	/* make move */
	move->makeMove();

	/* update other stuff like castle, en_passant, etc */
	updateOtherStuff(move);

	/* switch turn */
	if(getTurn() == COLOR_WHITE) {
		setTurn(COLOR_BLACK);
	}
	else {
		setTurn(COLOR_WHITE);
	}

	return 0;
}

void GameState::calculatePartialOptions(Move* m) {
	Square* oldS = m->getOldSquare();
	Square* newS = m->getNewSquare();
	Board* b = getBoard();
	vector<Piece*> *pieces;
	static vector<Piece*> calculating;
	calculating.clear(); 

	/* get own piece moved */
	Piece* me = m->getConsumed() ? newS->getPiece() : oldS->getPiece();
	assert(me != nullptr);

	if(b->getGameState()->getSquareEnPassant()) {
		pieces = b->getGameState()->getSquareEnPassant()->getAttackingPieces(COLOR_WHITE);
		if(pieces) {
			for(auto p : *pieces) {
				if(p->getType() == TYPE_PAWN)
					calculating.push_back(p);
			}
		}

		pieces = b->getGameState()->getSquareEnPassant()->getAttackingPieces(COLOR_BLACK);
		if(pieces) {
			for(auto p : *pieces) {
				if(p->getType() == TYPE_PAWN)
					calculating.push_back(p);
			}
		}
	}

	if(m->getEnPassant()) {
		pieces = m->getEnPassant()->getAttackingPieces(COLOR_WHITE);
		if(pieces) {
			for(auto p : *pieces) {
				if(p->getType() == TYPE_PAWN)
					calculating.push_back(p);
			}
		}

		pieces = m->getEnPassant()->getAttackingPieces(COLOR_BLACK);
		if(pieces) {
			for(auto p : *pieces) {
				if(p->getType() == TYPE_PAWN)
					calculating.push_back(p);
			}
		}
	}

	if(me->getType() == TYPE_PAWN && abs(newS->getY() - oldS->getY()) == 2) {
		if(b->getSquare(oldS->getX()-1, newS->getY()) && b->getSquare(oldS->getX()-1, newS->getY())->getPiece() && b->getSquare(oldS->getX()-1, newS->getY()) && b->getSquare(oldS->getX()-1, newS->getY())->getPiece()->getType() == TYPE_PAWN) {
			calculating.push_back(b->getSquare(oldS->getX()-1, newS->getY())->getPiece());
		}
			
		if(b->getSquare(oldS->getX()+1, newS->getY()) && b->getSquare(oldS->getX()+1, newS->getY())->getPiece() && b->getSquare(oldS->getX()+1, newS->getY()) && b->getSquare(oldS->getX()+1, newS->getY())->getPiece()->getType() == TYPE_PAWN) {
			calculating.push_back(b->getSquare(oldS->getX()+1, newS->getY())->getPiece());
		}
	}
	 
	pieces = oldS->getAttackingPieces(COLOR_WHITE);
	if(pieces) {
		for(auto p : *pieces) {
			calculating.push_back(p);
		}
	}

	pieces = oldS->getAttackingPieces(COLOR_BLACK);
	if(pieces) {
		for(auto p : *pieces) {
			calculating.push_back(p);
		}
	}

	pieces = newS->getAttackingPieces(COLOR_WHITE);
	if(pieces) {
		for(auto p : *pieces) {
			calculating.push_back(p);
		}
	}

	pieces = newS->getAttackingPieces(COLOR_BLACK);
	if(pieces) {
		for(auto p : *pieces) {
			calculating.push_back(p);
		}
	}

	calculating.push_back(me);

	int oldx = oldS->getX();
	int oldy = oldS->getY();
	int newx = newS->getX();
	int newy = newS->getY();

	// Recalculate pieces affected by an en passant capture.
	if (me->getType() == TYPE_PAWN &&
		oldx != newx &&
		oldy != newy &&
		newS == m->getEnPassant()) {

		Square* capturedSquare = b->getSquare(newx, oldy);

		assert(capturedSquare != nullptr);

		for (Color color : {COLOR_WHITE, COLOR_BLACK}) {
			auto* attackers = capturedSquare->getAttackingPieces(color);

			if (attackers) {
				calculating.insert(calculating.end(), attackers->begin(), attackers->end());
			}
		}
	}

	/* check king castle movements */
	Piece* king = NULL;
	king = b->getKing(getTurn());
	if(me != king) {
		calculating.push_back(king);
		/*int kingx = king->getSquare()->getX();
		int kingy = king->getSquare()->getY();
		if((!king->getMoves() && (oldy == kingy || newy == kingy)) || !king->getSquare()->getAttackingPieces(getOppTurn())->empty())
			king->calculate();*/
		//if(king->getColor()==COLOR_WHITE) { cout << "kingmoves="; king->displayMoveOptions(); }
	}

	king = b->getKing(getOppTurn());
	if(me != king) {
		calculating.push_back(king);
		/*int kingx = king->getSquare()->getX();
		int kingy = king->getSquare()->getY();
		if((!king->getMoves() && (oldy == kingy || newy == kingy)) || !king->getSquare()->getAttackingPieces(getTurn())->empty())
			king->calculate();*/
		//if(king->getColor()==COLOR_WHITE) { cout << "kingmoves="; king->displayMoveOptions(); }
	}
	
	/* calculate pawn moves on same file as old and new square */
	for(int i = -2; i<3; i++) {
	if(b->getSquare(oldx, oldy+i) && b->getSquare(oldx, oldy+i)->getPiece() && b->getSquare(oldx, oldy+i)->getPiece()->getType() == TYPE_PAWN && i != 0)
		calculating.push_back(b->getSquare(oldx, oldy+i)->getPiece());
	if(b->getSquare(newx, newy+i) && b->getSquare(newx, newy+i)->getPiece() && b->getSquare(newx, newy+i)->getPiece()->getType() == TYPE_PAWN && i != 0)
		calculating.push_back(b->getSquare(newx, newy+i)->getPiece());
	}

	moveOptions.clear();

	for (auto p : calculating) {
		assert(p != nullptr);
		assert(p->getSquare() != nullptr);
		assert(p->getSquare()->getBoard() == b);

		Square* s = p->getSquare();

		if (s->getPiece() != p) {
			std::cerr << "Invalid piece in calculating:"
					  << "\n  Move: " << m->getString()
					  << "\n  After undo: " << !m->getConsumed()
					  << "\n  Piece: " << p
					  << "\n  Type: " << p->getType()
					  << "\n  Color: " << p->getColor()
					  << "\n  Square: " << s->getX()
					  << ", " << s->getY()
					  << "\n  Actual occupant: " << s->getPiece()
					  << "\n  Captured: " << m->getCaptured()
					  << std::endl;

			assert(false);
		}

		p->calculate();
	}

	const auto& own = getBoard()->getPieces(getTurn());
	for (const auto& p : own) {
		assert(p != nullptr);
		assert(p->getSquare() != nullptr);
		assert(p->getSquare()->getPiece() == p);

		for (auto option : *p->getMoveOptions()) {
			Move move(b, option);

			assert(move.getOldSquare()->getPiece() == p);

			if (p->getType() == TYPE_PAWN &&
				move.getOldSquare()->getX() !=
					move.getNewSquare()->getX() &&
				!move.getNewSquare()->getPiece()) {

				//check added from AI
				if (move.getNewSquare() != getSquareEnPassant()) {
					bool recalculated = find(calculating.begin(), calculating.end(), p) != calculating.end();

					// NEW: Check if the pawn is registered as an attacker.
					Square* target = move.getNewSquare();

					auto* attackers = target->getAttackingPieces(p->getColor());
					bool registered = attackers && std::find(attackers->begin(), attackers->end(), p) != attackers->end();

					std::cerr << "Invalid cached pawn move:"
							  << "\n  Move: " << move.getString()
							  << "\n  Previous move: " << m->getString()
							  << "\n  After undo: " << !m->getConsumed()
							  << "\n  Pawn recalculated: " << recalculated
							  << "\n  Pawn: " << p
							  << "\n  En passant: " << getSquareEnPassant()
							  << "\n  Registered as attacker: " << registered
							  << "\n  Previous en passant: " << m->getEnPassant()
							  << "\n  Destination: " << target
							  << std::endl;

					std::cerr << "  Pawn moves: " << p->getMoves()
							  << "\n  Pawn position: "
							  << p->getSquare()->getX() << ", "
							  << p->getSquare()->getY()
							  << std::endl;

					std::cerr << "Move history: ";

					for (const auto& pastMove : *getPastMoves()) {
						std::cerr << pastMove << " ";
					}

					std::cerr << std::endl;
					
					assert(false);
				}
			}
		}

		moveOptions.insert(moveOptions.begin(),
						   p->getMoveOptions()->begin(),
						   p->getMoveOptions()->end());
	}
	//displayMoveOptions();
}

void GameState::calculateRawOptions() {
	Board* b = getBoard();
	moveOptions.clear();

	/* calculate opponent possible moves first */
	const auto& opponentPieces = b->getPieces(getOppTurn());
	for(const auto& p : opponentPieces) {
		p->calculate();
	}

	/* get own move options */
	const auto& ownPieces = b->getPieces(getTurn());
	for(const auto& p : ownPieces) {
		p->calculate();
		//vector<unsigned int> pieceMoveOptions = *(p->getMoveOptions());
		moveOptions.insert(moveOptions.begin(), p->getMoveOptions()->begin(), p->getMoveOptions()->end());
	}
}

/* TODO: improve king check validation cycles
 */
void GameState::calculateOptions() {
	vector<Square *>* ls;
	Board* b = getBoard();

	Piece* king = b->getKing(getTurn());

	assert(king != nullptr);

	moveOptions.clear();

	/* calculate opponent possible moves first */
	const auto& opponentPieces = b->getPieces(getOppTurn());
	for(const auto& p : opponentPieces) {
		p->calculate();
	}

	king->calculate();
	//vector<unsigned int> kingOptions = *(king->getMoveOptions());
	vector<Piece *>* ap = king->getSquare()->getAttackingPieces(getOppTurn());

	int attacking = 0;

	for(auto I = ap->begin(); I != ap->end(); I++) {
		attacking++;
	}

	if(attacking >= 2) {
		moveOptions.insert(moveOptions.begin(), king->getMoveOptions()->begin(), king->getMoveOptions()->end());
		return;
	}

	/* Get own move options */
	const auto& ownPieces = b->getPieces(getTurn());
	for(const auto& p : ownPieces) {
		if(p != king) {
			p->calculate();
		}
		//vector<unsigned int> pieceMoveOptions = *(p->getMoveOptions());
		moveOptions.insert(moveOptions.begin(), p->getMoveOptions()->begin(), p->getMoveOptions()->end());
	}

	/* Validate king check */
	if(attacking == 1) {
		vector<unsigned int> mOptions;
		Piece* enemy = ap->front();
		switch(enemy->getType()) {
			case TYPE_KING:
			case TYPE_PAWN:
			case TYPE_KNIGHT:
				mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
				for(auto I = mOptions.begin(); I != mOptions.end(); I++) {
					Move move(getBoard(), (*I));
					Move* m = &move;
					if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare()) {
						removeMoveOptions((*I));
					}
					else if (m->getOldSquare()->getPiece()->getType() == TYPE_KING && abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
						removeMoveOptions((*I));
					}
				}
				break;
			case TYPE_BISHOP:
			case TYPE_ROOK:
			case TYPE_QUEEN:
				ls = enemy->getAttackedSquares();
				mOptions = moveOptions; //need to copy because we are iterating and we might remove an element
				for(auto I = mOptions.begin(); I != mOptions.end(); I++) {
					Move move(getBoard(), (*I));
					Move* m = &move;
					bool saved = false;
					for(auto J = ls->begin(); J != ls->end(); J++) {
						Square* s = *J;
						//bishop squares
						if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
							(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
							((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
							(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY()))) {
							if(s == m->getNewSquare()) saved = true;
						}
						//rook squares
						if(((s->getX() < king->getSquare()->getX() && s->getX() > enemy->getSquare()->getX()) ||
							(s->getX() > king->getSquare()->getX() && s->getX() < enemy->getSquare()->getX())) &&
							(s->getY() == king->getSquare()->getY())) {
							if(s == m->getNewSquare()) saved = true;
						}
						if(((s->getY() < king->getSquare()->getY() && s->getY() > enemy->getSquare()->getY()) ||
							(s->getY() > king->getSquare()->getY() && s->getY() < enemy->getSquare()->getY())) &&
							(s->getX() == king->getSquare()->getX())) {
							if(s == m->getNewSquare()) saved = true;
						}
					}
					if(m->getOldSquare()->getPiece()->getType() != TYPE_KING && enemy->getSquare() != m->getNewSquare() && !saved) {
						removeMoveOptions((*I));
					}
				}

				/* Check king corner case */
				/* TODO: find a better way */
				int diffx = king->getSquare()->getX() - enemy->getSquare()->getX();
				int diffy = king->getSquare()->getY() - enemy->getSquare()->getY();
				if((enemy->getType() == TYPE_BISHOP) || (enemy->getType() == TYPE_QUEEN && (diffx && diffy)))
					for(auto I = king->getMoveOptions()->begin(); I != king->getMoveOptions()->end(); I++) {
						Move move(getBoard(), (*I));
						Move* m = &move;
						if(abs(m->getNewSquare()->getX()-enemy->getSquare()->getX()) == abs(m->getNewSquare()->getY()-enemy->getSquare()->getY())) {
							if(m->getNewSquare() != enemy->getSquare())  {
								removeMoveOptions((*I));
							}
						} else if (abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
							removeMoveOptions((*I));
						}
					}
				else if (enemy->getType() == TYPE_ROOK || (enemy->getType() == TYPE_QUEEN && ((!diffx && diffy) || (diffx && !diffy)))) {
					for(auto I = king->getMoveOptions()->begin(); I != king->getMoveOptions()->end(); I++) {
						Move move(getBoard(), (*I));
						Move* m = &move;
						if((m->getNewSquare()->getX()==enemy->getSquare()->getX()) || m->getNewSquare()->getY()==enemy->getSquare()->getY()) {
							if(m->getNewSquare() != enemy->getSquare()) {
								removeMoveOptions((*I));
							}
						} else if (abs(m->getNewSquare()->getX() - m->getOldSquare()->getX()) == 2) {
							removeMoveOptions((*I));
						}
					}
				}
				break;

		}
	}

	/* Validate not moving if allowing king check */
	vector<unsigned int> mOptions = moveOptions;
	for(auto I = mOptions.begin(); I != mOptions.end(); I++) {
		Move move(getBoard(), (*I));
		Move* m = &move;
		Piece* p = m->getOldSquare()->getPiece();
		if(p->getType() != TYPE_KING) {
			vector<Piece *>* ap = p->getSquare()->getAttackingPieces(getOppTurn());
			if(!ap->empty()) {
				for(auto J = ap->begin(); J != ap->end(); J++) {
					Piece* op = *J;
					bool foundOne = false;					
					switch(op->getType()) {
						default:
							break;
						case TYPE_BISHOP:
						case TYPE_ROOK:
						case TYPE_QUEEN:
							int diffx = p->getSquare()->getX() - op->getSquare()->getX();
							int diffy = p->getSquare()->getY() - op->getSquare()->getY();
							int s1 = diffx > 0 ? 1 : -1;
							int s2 = diffy > 0 ? 1 : -1;		
							if((op->getType() == TYPE_BISHOP) || (op->getType() == TYPE_QUEEN && (diffx && diffy))) {
								for(int i = 1; i < MAX_WIDTH; i++) {
									Square* s = b->getSquare(op->getSquare()->getX()+(i*s1), op->getSquare()->getY()+(i*s2));
									if(s && s != m->getNewSquare()) {
										if(s == king->getSquare()) {
												foundOne=true;
												break;
										}
										else if(s->getPiece() && s->getPiece() != p)
												break;
									}
									else {
										break;
									}
								}
							}
							else {
								for(int i = 1; i < MAX_WIDTH; i++) {
									if(diffx) {
										Square* s = b->getSquare(op->getSquare()->getX()+(i*s1), op->getSquare()->getY());
										if(s && s != m->getNewSquare()) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece() && s->getPiece() != p)
													break;
										}
										else {
											break;
										}
									}
									if(diffy) {
										Square* s = b->getSquare(op->getSquare()->getX(), op->getSquare()->getY()+(i*s2));
										if(s && s != m->getNewSquare()) {
											if(s == king->getSquare()) {
													foundOne=true;
													break;
											}
											else if(s->getPiece() && s->getPiece() != p)
													break;
										}
										else {
											break;
										}
									}
								}
							}
						
							
							break;
					}

					if(foundOne && (m->getNewSquare()->getPiece() && m->getNewSquare()->getPiece() != op)) {
						removeMoveOptions((*I));
						break;
					}
				}
			}
			
		}
	}
	
}

void GameState::getRandomBitStrings() {
		srand(time(NULL));

		if(GameState::keybitstrings[0] != 0)
			return;
		int i = 0;
		while (i < 1000) {
			unsigned int r = rand();
			bool found=false;
			for(int j = 0; j < i; j++) {
				if(GameState::keybitstrings[j] == r) {
					found = true;
					break;
				}
			}
			if(!found) {
				GameState::keybitstrings[i] = r;
				i++;
			}
		}

		if(GameState::lockbitstrings[0] != 0)
			return;
		i = 0;
		while (i < 1000) {
			unsigned int r = rand();
			bool found=false;
			for(int j = 0; j < i; j++) {
				if(GameState::lockbitstrings[j] == r) {
					found = true;
					break;
				}
			}
			if(!found) {
				GameState::lockbitstrings[i] = r;
				i++;
			}
		}
}

void GameState::calculateHashKey() {
	unsigned int hash = 0;
	int pos;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) {
			pos = (i*MAX_WIDTH+j)*13;
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if(p != NULL) {
				if(p->getColor() == COLOR_BLACK)
					pos+=6;
				if(p->getType() == TYPE_PAWN)
					pos+=1;
				if(p->getType() == TYPE_BISHOP)
					pos+=2;
				if(p->getType() == TYPE_KNIGHT)
					pos+=3;
				if(p->getType() == TYPE_ROOK)
					pos+=4;
				if(p->getType() == TYPE_QUEEN)
					pos+=5;
				if(p->getType() == TYPE_KING)
					pos+=6;
			}
			hash = hash ^ keybitstrings[pos];
		}

	/* color to move */	
	pos = (64 * 13);
	if(getTurn() == COLOR_WHITE)
		hash = hash ^ keybitstrings[pos];
	else
		hash = hash ^ keybitstrings[pos+1];

	/* short castle for white */	
	if(getShortCastle(COLOR_WHITE))
		hash = hash ^ keybitstrings[pos+2];
	else 
		hash = hash ^ keybitstrings[pos+3];

	/* short castle for black */
	if(getShortCastle(COLOR_BLACK))
		hash = hash ^ keybitstrings[pos+4];
	else 
		hash = hash ^ keybitstrings[pos+5];

	/* long castle for white */
	if(getLongCastle(COLOR_WHITE))
		hash = hash ^ keybitstrings[pos+6];
	else 
		hash = hash ^ keybitstrings[pos+7];

	/* long castle for black */
	if(getLongCastle(COLOR_BLACK))
		hash = hash ^ keybitstrings[pos+8];
	else 
		hash = hash ^ keybitstrings[pos+9];

	/* square en passant */
	if(!getSquareEnPassant())
		hash = hash ^ keybitstrings[pos+10];
	else 
		hash = hash ^ keybitstrings[pos+11+getSquareEnPassant()->getX()];

	setHashKey(hash);
}

void GameState::calculateHashLock() {
	unsigned int hash = 0;
	int pos;
	for(int i=0;i<MAX_WIDTH;i++)
		for(int j=0;j<MAX_HEIGHT;j++) {
			pos = (i*MAX_WIDTH+j)*13;
			Piece* p = getBoard()->getSquare(i,j)->getPiece();
			if(p != NULL) {
				if(p->getColor() == COLOR_BLACK)
					pos+=6;
				if(p->getType() == TYPE_PAWN)
					pos+=1;
				if(p->getType() == TYPE_BISHOP)
					pos+=2;
				if(p->getType() == TYPE_KNIGHT)
					pos+=3;
				if(p->getType() == TYPE_ROOK)
					pos+=4;
				if(p->getType() == TYPE_QUEEN)
					pos+=5;
				if(p->getType() == TYPE_KING)
					pos+=6;
			}
			hash = hash ^ lockbitstrings[pos];
		}

	/* color to move */	
	pos = (64 * 13);
	if(getTurn() == COLOR_WHITE)
		hash = hash ^ lockbitstrings[pos];
	else
		hash = hash ^ lockbitstrings[pos+1];

	/* short castle for white */	
	if(getShortCastle(COLOR_WHITE))
		hash = hash ^ lockbitstrings[pos+2];
	else 
		hash = hash ^ lockbitstrings[pos+3];

	/* short castle for black */
	if(getShortCastle(COLOR_BLACK))
		hash = hash ^ lockbitstrings[pos+4];
	else 
		hash = hash ^ lockbitstrings[pos+5];

	/* long castle for white */
	if(getLongCastle(COLOR_WHITE))
		hash = hash ^ lockbitstrings[pos+6];
	else 
		hash = hash ^ lockbitstrings[pos+7];

	/* long castle for black */
	if(getLongCastle(COLOR_BLACK))
		hash = hash ^ lockbitstrings[pos+8];
	else 
		hash = hash ^ lockbitstrings[pos+9];

	/* square en passant */
	if(!getSquareEnPassant())
		hash = hash ^ lockbitstrings[pos+10];
	else 
		hash = hash ^ lockbitstrings[pos+11+getSquareEnPassant()->getX()];

	setHashLock(hash);
}

unsigned int GameState::getHashKey() {
	return hashkey;
}

unsigned int GameState::getHashLock() {
	return hashlock;
}

void GameState::setHashKey(unsigned int hash) {
	hashkey = hash;
}

void GameState::setHashLock(unsigned int lock) {
	hashlock = lock;
}

bool GameState::getShortCastle(Color color) {
	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(7,((color == COLOR_WHITE) ? 0 : 7))->getPiece();

	if(!rook || rook->getType() != TYPE_ROOK)
		return false;
	
	if(king->getMoves() == 0 && rook->getMoves() == 0)
		return true;

	return false;
}

bool GameState::getLongCastle(Color color) {
	Piece* king = getBoard()->getKing(color);
	Piece* rook = getBoard()->getSquare(0,((color == COLOR_WHITE) ? 0 : 7))->getPiece();

	if(!rook || rook->getType() != TYPE_ROOK)
		return false;
	
	if(king->getMoves() == 0 && rook->getMoves() == 0)
		return true;

	return false;
}
