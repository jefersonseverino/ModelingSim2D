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

/* =============== Functions Translation =============== */



/* =============== State Machines Translation =============== */

/* =============== Software Operation Translation =============== */
class OPERATIONS_DOKICKER_Robosim {
	struct doKicker : sc::state_machine<doKicker, initial>{};
	/*Node functions.*/
	
};
