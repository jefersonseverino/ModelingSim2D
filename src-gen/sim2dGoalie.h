#include <typeinfo>
#include "rcsc/geom/vector_2d.h"
#include <boost/statechart/custom_reaction.hpp>
#include <boost/statechart/termination.hpp>

#include <boost/statechart/event.hpp>
#include <boost/statechart/result.hpp>
#include <boost/statechart/simple_state.hpp>
#include <boost/statechart/state.hpp>
#include <boost/statechart/state_machine.hpp>
#include <boost/statechart/transition.hpp>
#include <rcsc/player/soccer_action.h>
#include <rcsc/player/world_model.h>
#include <rcsc/player/player_agent.h>

namespace sc = boost::statechart;
using namespace rcsc;

/* =============== Interfaces Translation =============== */
void doMove(PlayerAgent*  agent);
void stop();
void doDribble();
void doShoot();
void doCatch();
void doTackle();
void doClearBall();
void doBodyIntercept();

/* =============== Functions Translation =============== */



/* =============== State Machines Translation =============== */
class GOALIE_GOALIESTM_Robosim : rcsc::SoccerBehavior {
public:
	struct GoalieStm_i;
	struct GoalieStm : sc::state_machine<GoalieStm, GoalieStm_i>{};
	bool execute(rcsc::PlayerAgent* agent) override;
	struct Transition : sc::event<Transition> {};
	// Variable declaration
	static const WorldModel&  wm;
	static bool insideGoalieArea;
	static bool bodyInterceptAct;
	static bool isTacklePossible;
	static Vector2D blockPoint;
	static PlayerAgent*  agent;
	static bool catchable;
	// Functions signatures
	static bool checkBody(Vector2D ball);
	static bool isInOurPenaltyArea(PlayerAgent*  agent);
	static bool checkTackle(PlayerAgent*  agent);
	static Vector2D calculateBlockPoint(Vector2D ball, Vector2D goalPos);
	static bool isCatchable(PlayerAgent*  agent);
	static bool isKickable(PlayerAgent*  agent);
	/*Node functions.*/
	/* Initial Node from state machine.*/
	struct i0 : sc::state < i0, GoalieStm > {
		
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
				return transit<SdoCatch>();
		}
	};
	
		struct SdoCatch : sc::state < SdoCatch, GoalieStm > {
	SdoCatch(my_context ctx) : my_base(ctx) {
		insideGoalieArea = isInOurPenaltyArea(agent);
		catchable = isCatchable(agent);
	};
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j4>();
		}
	};
	
		struct SClearBall : sc::simple_state < SClearBall, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j5>();
		}
	};
	
		struct SdoTackle : sc::state < SdoTackle, GoalieStm > {
	SdoTackle(my_context ctx) : my_base(ctx) {
		isTacklePossible = checkTackle(agent);
	};
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j6>();
		}
	};
	
		struct SdoMove : sc::simple_state < SdoMove, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<j3>();
		}
	};
	
	struct j3 : sc::simple_state < j3, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			return transit<f0>();
		}
	};
	
	struct j4 : sc::simple_state < j4, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if((catchable && insideGoalieArea)) {
				doCatch();
				return transit<j3>();
			}
			else if(!(catchable && insideGoalieArea)) {
				return transit<SClearBall>();
			}
		}
	};
	
	struct j5 : sc::simple_state < j5, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if(isKickable) {
				doClearBall();
				return transit<j3>();
			}
			else if(!isKickable) {
				return transit<SdoTackle>();
			}
		}
	};
	
	struct j6 : sc::simple_state < j6, GoalieStm > {
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
			if(isTacklePossible) {
				doTackle();
				return transit<j3>();
			}
			else if(!isTacklePossible) {
				return transit<SdoMove>();
			}
		}
	};
	
	/* Final Node from state machine.*/
	struct f0 : sc::simple_state < f0, GoalieStm > {
		
		using reactions = sc::custom_reaction<Transition>;
		sc::result react(const Transition &){
				return terminate();
		}
	};
	
};

/* =============== Software Operation Translation =============== */
