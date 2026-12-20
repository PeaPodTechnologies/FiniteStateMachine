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

  template <typename T, typename R> FlagSetCondition<T, R>::FlagSetCondition(comparators_t cmp, const T& ref, Flag<R>* flag, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(cmp, ref, getReference) { }

  template <typename T, typename R> FlagSetCondition<T, R>::FlagSetCondition(comparators_t cmp, const T& ref, Flag<R>* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(cmp, ref, invert, getReference) { }

  template <typename T, typename R> FlagSetCondition<T, R>::FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag<R>* flag, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(key, cmp, ref, getReference) { }

  template <typename T, typename R> FlagSetCondition<T, R>::FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag<R>* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference) : flag(flag), ConditionalCallback<T>(key, cmp, ref, invert, getReference) { }

  template <typename T, typename R> void FlagSetCondition<T, R>::childCallback(bool comp, const T& val, const T& ref) {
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

  template <typename R> BangBangFlagSet<R>::BangBangFlagSet(const Number& lo, const Number& hi, Flag<R>* flag) : low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), FlagSetCondition<Number>(CMP_LES, low, flag, (double)hi < (double)lo) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     FSM_DEBUG_SERIAL.print(_F("New BangBang FlagSet ["));
    //     FSM_DEBUG_SERIAL.print((double)lo);
    //     FSM_DEBUG_SERIAL.print(", ");
    //     FSM_DEBUG_SERIAL.print((double)hi);
    //     FSM_DEBUG_SERIAL.print("]\n");
    //   #endif
    // #endif
  }

  template <typename R> BangBangFlagSet<R>::BangBangFlagSet(fsm_key_t key, const Number& lo, const Number& hi, Flag<R>* flag) : low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), FlagSetCondition<Number>(key, CMP_LES, low, flag, (double)hi < (double)lo) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     FSM_DEBUG_SERIAL.print(_F("New BangBang FlagSet ["));
    //     FSM_DEBUG_SERIAL.print((double)lo);
    //     FSM_DEBUG_SERIAL.print(", ");
    //     FSM_DEBUG_SERIAL.print((double)hi);
    //     FSM_DEBUG_SERIAL.print("]\n");
    //   #endif
    // #endif
  }

  template <typename R> void BangBangFlagSet<R>::childCallback(bool comp, const Number& val, const Number& ref) {
    this->state = (ref == this->high);
    bool _  = !(this->invert ^ this->state);

    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_ ? _F("BBFLAG 1") : _F("BBFLAG 0"));
      #else
      String m = _F("BangBang FlagSet ");
      m += this->state ? 1 : 0;
      FSM_DEBUG_SERIAL.println(m);

      //   FSM_DEBUG_SERIAL.print(_F("BangBang (High)\n"));
      //   DEBUG_DELAY();
      // } else {
      //   DEBUG_DELAY();
      //   FSM_DEBUG_SERIAL.print(_F("BangBang (Low)\n"));
      //   DEBUG_DELAY();
      // }
      #endif
    #endif

    // state ? comp : !comp;
    // T XOR T = T
    // F XOR T = F
    // T XOR F = F
    // F XOR F = T
    // comp = !(comp ^ this->state);
    // comp = this->state ? comp : !comp;

    // #ifdef FSM_DEBUG_SERIAL
    //   DEBUG_DELAY();
    //   FSM_DEBUG_SERIAL.print(_F("Flag Set ("));
    //   FSM_DEBUG_SERIAL.print(_ ? "true" : "false");
    //   FSM_DEBUG_SERIAL.print(")\n");
    //   DEBUG_DELAY();
    // #endif
    this->flag->set(_);
  }

  template <typename R> const Number& BangBangFlagSet<R>::childReference(const Number& val) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(this->state ? _F("BBREF 1") : _F("BBREF 0"));
      #else
        String m = _F("Flag BangBang State: ");
        m += this->state ? "Hi" : "Lo";
      #endif
    #endif
    if (this->state && val <= this->low) {
      this->setComparator(CMP_LES);
      this->triggered = false;
      this->state = false;
      #ifdef FSM_DEBUG_SERIAL
        #ifndef FSM_DEBUG_USE_BP
          m += _F(", Expecting Low");
        #endif
      #endif
    } else if (!this->state && val >= this->high) {
      this->setComparator(CMP_GTR);
      this->triggered = false;
      this->state = true;
      #ifdef FSM_DEBUG_SERIAL
        #ifndef FSM_DEBUG_USE_BP
          m += _F(", Expecting High");
        #endif
      #endif
    }
    #ifdef FSM_DEBUG_SERIAL
      #ifndef FSM_DEBUG_USE_BP
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
      #endif
    #endif

    return this->state ? this->high : this->low;
  }

  template <typename R> void BangBangFlagSet<R>::callOperator(const Number& val, const Number& ref) {
    bool result = compare(this->comparator, val, ref);
    if(!this->triggered && result) {
      #ifdef FSM_DEBUG_SERIAL
        #ifdef FSM_DEBUG_USE_BP
          BP_JSON(_F("BBFCOP 1"));
        #else
          FSM_DEBUG_SERIAL.println(_F("Flag BangBang Triggered"));
        #endif
      #endif

      this->triggered = true;
      this->executeCallback(val, ref);
    } else if(!result) {
      // Reset
      #ifdef FSM_DEBUG_SERIAL
        #ifdef FSM_DEBUG_USE_BP
          BP_JSON(_F("BBFCOP 0"));
        #else
          FSM_DEBUG_SERIAL.println(_F("Flag BangBang Trigger Reset"));
        #endif
      #endif
      this->triggered = false;
    }
  }

  template <typename R> void LatchingFlagSet<R>::callOperator(const bool& val, const bool& ref) {
    bool result = compare(this->comparator, val, ref);
    if(!this->triggered && result) {
      #ifdef FSM_DEBUG_SERIAL
        #ifdef FSM_DEBUG_USE_BP
          BP_JSON(_F("LAFCOP 1"));
        #else
          FSM_DEBUG_SERIAL.println(_F("Flag Latch Triggered"));
        #endif
      #endif
      this->executeCallback(val, ref);
      this->triggered = true;
    } else if(!result) {
      // Reset
      #ifdef FSM_DEBUG_SERIAL
        #ifdef FSM_DEBUG_USE_BP
          BP_JSON(_F("LAFCOP 0"));
        #else
          FSM_DEBUG_SERIAL.println(_F("Flag Latch Trigger Reset"));
        #endif
      #endif
      this->triggered = false;
    }
  }

  template <typename R> LatchingFlagSet<R>::LatchingFlagSet(Flag<R>* flag, bool invert) : FlagSetCondition<bool>(CMP_EQU, !invert, flag, invert) { }

  template <typename R> LatchingFlagSet<R>::LatchingFlagSet(fsm_key_t key, Flag<R>* flag, bool invert) : FlagSetCondition<bool>(key, CMP_EQU, !invert, flag, invert) { }


  template <typename R> void LatchingFlagSet<R>::childCallback(bool comp, const bool& val, const bool& ref) {
    this->state = !ref;
    this->triggered = false;
    bool _ = val ^ ref;

    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_ ? _F("LAFCAL 1") : _F("LAFCAL 0"));
      #else
        String m = _F("Flag Latch ");
        m += val ? _F("(High), ") : _F("(Low), ");
      #endif
    #endif


    // Cast void* cb fn pointer to appropriate type and call
    #ifdef FSM_DEBUG_SERIAL
      #ifndef FSM_DEBUG_USE_BP
        m += _F("Flag Set (");
        m += stateToString(_);
        m += ')';
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
      #endif
    #endif
    
    this->flag->set(_);
  }

  template <typename R> const bool& LatchingFlagSet<R>::childReference(const bool& val) { return this->state; }

};

#endif
#endif
#endif