#ifndef FSM_STATELINKER_H_
#error __FILE__ should only be included AFTER <statelinker.h>
#endif

#ifndef FSM_STATE_H_
#error __FILE__ should only be included AFTER <state.h>
#endif

#ifdef FSM_STATELINKER_H_
#ifdef FSM_STATE_H_

#ifndef FSM_STATELINKER_T_
#define FSM_STATELINKER_T_

#include <debug_fsm.h>

// #error STATELINKER.TPP

namespace FSM {

  typedef void (*const flagSetCB_t)(bool);

  template <typename T> FlagSetCondition<T>::FlagSetCondition(comparators_t cmp, const T& ref, Flag* flag, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(cmp, ref, getReference) { }

  template <typename T> FlagSetCondition<T>::FlagSetCondition(comparators_t cmp, const T& ref, Flag* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(cmp, ref, invert, getReference) { }

  template <typename T> FlagSetCondition<T>::FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag* flag, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(key, cmp, ref, getReference) { }

  template <typename T> FlagSetCondition<T>::FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(key, cmp, ref, invert, getReference) { }

  template <typename T> void FlagSetCondition<T>::childCallback(bool comp, const T& val, const T& ref) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(comp ? _F("FLAGCB 1") : _F("FLAGCB 0"));
      #else
        String m = _F("Flag Set (");
        m += stateToString(comp);
        m += ')';
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
        // delay(1);
      #endif
    #endif
    this->flag->set(comp);
  }
};

#endif
#endif
#endif