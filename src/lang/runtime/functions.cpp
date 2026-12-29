#include "functions.hpp"
#include "lang/runtime/runtime.hpp"
#include "lib/objectState.hpp"

#include <Geode/ObjectIDs.hpp>

namespace sculptor::lang {

    void registerFunctions() {

        registerOperatorFunctions();        
        registerMathFunctions();        
        registerTrigFunctions(); 
        registerConstructorFunctions();
        registerPathFunctions();        
        registerMiscFunctions();    
        registerVectorFunctions();           
        registerListFunctions();

    }

}