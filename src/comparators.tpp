#ifndef FSM_COMPARATORS_H_
#error __FILE__ should only be included AFTER <comparators.h>
// #include <comparators.h>
#endif

#ifdef FSM_COMPARATORS_H_

#ifndef FSM_COMPARATORS_T_
#define FSM_COMPARATORS_T_

// #error COMPARATORS.TPP

#include <debug_fsm.h>

// TODO: All T args in callbacks -> const T&
// TODO: Replace all OneShot with Latching (duh)

// WITH KEYS WITH INVERT

// comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, cb_getref_t getReference

namespace FSM {

  template <typename T, typename R> ConditionalCallback<T, R>::~ConditionalCallback() {
    if(this->ownsCallbackArgs && this->callbackArgs != nullptr) delete this->callbackArgs;
  }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : Conditional<T>(cmp, ref, invert), key(key), callback(cb), callbackArgs(callbackArgs), ownsCallbackArgs(ownsCallbackArgs), callbacktype(cbtype), chainState(chainState), getReference(getReference) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON();
      #else
        String m = _F("New Callback ");
        // if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; } else { m += 'X'; }
        if(this->key != FSM_KEY_NULL) { m += '\''; m += this->key; m += '\''; } else { m += 'X'; }
        m += ' ';
        m += parseComparator(cmp);
        m += ' ';
        m += stateToString<T>(ref);
        if(this->invert) m += _F(" (INV)");
        if(getReference != nullptr) m += _F(" (DYN)");
        if(this->callback == nullptr) {
          m += _F(", CB None");
        } else {
          m += _F(", CB Args [");
          if(this->callbacktype >= CB_COMP) {
            m += _F("bool");
          }
          if(this->callbacktype >= CB_COMPVAL) {
            m += _F(", val");
          }
          if(this->callbacktype >= CB_COMPVALREF) {
            m += _F(", ref");
          }
          if(this->callbacktype >= CB_COMPVALREFARGS) {
            m += _F(", args");
          }
          m+= _F("] @0x");
          m += String((unsigned long)this->callback, HEX);
        }
        if(this->chainState != nullptr) {
          m += _F(", Chain State '");
          m += this->chainState->getKey();
          m += _F("'");
        }
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
      #endif
    #endif
  }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_NONE, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMP, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVAL, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVALREF, invert, chainState, getReference) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, State<R, R>* chainState, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVALREFARGS, invert, chainState, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, cb, CB_COMPVALREFARGS, invert, chainState, getReference, &callbackArgs, false) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, nullptr, CB_COMP, invert, nullptr, getReference) { }

  // WITH KEYS WITHOUT INVERT

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, State<R, R>* chainState, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T, R>(key, cmp, ref, cb, cbtype, false, chainState, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_NONE, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMP, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVAL, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVALREF, chainState, getReference) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback<T, R>(key, cmp, ref, (const void*)cb, CB_COMPVALREFARGS, chainState, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, cb, &callbackArgs, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_getref_t getReference) : ConditionalCallback<T, R>(key, cmp, ref, nullptr, CB_COMP, false, nullptr, getReference) { }

  // WITHOUT KEYS WITH INVERT

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T, R>(FSM_KEY_NULL, cmp, ref, cb, cbtype, invert, chainState, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_NONE, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMP, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVAL, invert, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, bool invert, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVALREF, invert, chainState, getReference) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, State<R, R>* chainState, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVALREFARGS, invert, chainState, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, cb, invert, &callbackArgs, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference) : ConditionalCallback<T, R>(FSM_KEY_NULL, cmp, ref, nullptr, CB_COMP, invert, nullptr, getReference) { }

  // WITHOUT KEYS WITHOUT INVERT

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, State<R, R>* chainState, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T, R>(FSM_KEY_NULL, cmp, ref, cb, cbtype, chainState, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_NONE, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMP, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVAL, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVALREF, chainState, getReference) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback<T, R>(cmp, ref, (const void*)cb, CB_COMPVALREFARGS, chainState, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, State<R, R>* chainState, cb_getref_t getReference) : ConditionalCallback<T, R>(cmp, ref, cb, &callbackArgs, chainState, getReference) { }

  template <typename T, typename R> ConditionalCallback<T, R>::ConditionalCallback(comparators_t cmp, const T& ref, cb_getref_t getReference) : ConditionalCallback<T, R>(FSM_KEY_NULL, cmp, ref, nullptr, CB_COMP, false, nullptr, getReference) { }

  // R != void METHODS

  // R != void METHODS

  template <typename T, typename R> R ConditionalCallback<T, R>::childCallback(bool comp, const T& val, const T& ref) { return R(); }
  template <typename T, typename R> const T& ConditionalCallback<T, R>::childReference(const T& val) { return this->reference; }

  template <typename T, typename R> void ConditionalCallback<T, R>::operator()(const T& val) {
    if(this->disabled) return;
    if(this->getReference != nullptr) this->reference = this->getReference(val);
    else this->reference = this->childReference(val);
    this->callOperator(val, this->reference);
  }

  template <typename T, typename R> void ConditionalCallback<T, R>::operator()(const T& val, const T& ref) { this->callOperator(val, ref); }

  template <typename T, typename R> void ConditionalCallback<T, R>::callOperator(const T& val, const T& ref) {
    if(Conditional<T>::compare(this->comparator, val, ref)) this->executeCallback(val, ref);
  }

  template <typename T, typename R> void ConditionalCallback<T, R>::executeCallback(const T& val, const T& ref) {
    bool result = this->invert ? false : true;

    if(this->callback == nullptr) {
      R callbackResult = this->childCallback(result, val, ref);
      if(this->chainState != nullptr) this->chainState->set(callbackResult);
      return;
    }

    R callbackResult;
    switch(this->callbacktype) {
      case CB_NONE:
        callbackResult = ((cb_none_t)this->callback)();
        break;
      case CB_COMP:
        callbackResult = ((cb_comp_t)this->callback)(result);
        break;
      case CB_COMPVAL:
        callbackResult = ((cb_compval_t)this->callback)(result, val);
        break;
      case CB_COMPVALREF:
        callbackResult = ((cb_compvalref_t)this->callback)(result, val, ref);
        break;
      case CB_COMPVALREFARGS:
        callbackResult = ((cb_compvalrefargs_t)this->callback)(result, val, ref, this->callbackArgs);
        break;
    }
    if(this->chainState != nullptr) this->chainState->set(callbackResult);
  }

  template <typename T, typename R> void ConditionalCallback<T, R>::enable(const T& val) {
    this->disabled = false;
    this->executeCallback(val, this->reference);
  }

  // ======= R = void SPECIALIZATION ========

  template <typename T> ConditionalCallback<T>::~ConditionalCallback() {
    if(this->ownsCallbackArgs && this->callbackArgs != nullptr) delete this->callbackArgs;
  }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : Conditional<T>(cmp, ref, invert), key(key), callback(cb), callbackArgs(callbackArgs), ownsCallbackArgs(ownsCallbackArgs), callbacktype(cbtype), getReference(getReference) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON();
      #else
        String m = _F("New Callback (R void)");
        // if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; } else { m += 'X'; }
        if(this->key != FSM_KEY_NULL) { m += '\''; m += this->key; m += '\''; } else { m += 'X'; }
        m += ' ';
        m += parseComparator(cmp);
        m += ' ';
        m += stateToString<T>(ref);
        if(this->invert) m += _F(" (INV)");
        if(getReference != nullptr) m += _F(" (DYN)");
        if(this->callback == nullptr) {
          m += _F(", CB None");
        } else {
          m += _F(", CB Args [");
          if(this->callbacktype >= CB_COMP) {
            m += _F("bool");
          }
          if(this->callbacktype >= CB_COMPVAL) {
            m += _F(", val");
          }
          if(this->callbacktype >= CB_COMPVALREF) {
            m += _F(", ref");
          }
          if(this->callbacktype >= CB_COMPVALREFARGS) {
            m += _F(", args");
          }
          m+= _F("] @0x");
          m += String((unsigned long)this->callback, HEX);
        }
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
      #endif
    #endif
  }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_NONE, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMP, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVAL, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVALREF, invert, getReference) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVALREFARGS, invert, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, cb, invert, &callbackArgs, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, nullptr, CB_COMP, invert, getReference) { }

  // WITH KEYS WITHOUT INVERT

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T>::ConditionalCallback(key, cmp, ref, cb, cbtype, false, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_NONE, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMP, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVAL, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVALREF, getReference) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback(key, cmp, ref, (const void*)cb, CB_COMPVALREFARGS, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, cb, &callbackArgs, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_getref_t getReference) : ConditionalCallback(key, cmp, ref, nullptr, CB_COMP, getReference) { }

  // WITHOUT KEYS WITH INVERT

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T>(FSM_KEY_NULL, cmp, ref, cb, cbtype, invert, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_NONE, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMP, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVAL, invert, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, bool invert, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVALREF, invert, getReference) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVALREFARGS, invert, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, cb_getref_t getReference) : ConditionalCallback(cmp, ref, cb, invert, &callbackArgs, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference) : ConditionalCallback(cmp, ref, nullptr, CB_COMP, invert, getReference) { }

  // WITHOUT KEYS WITHOUT INVERT

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, cb_getref_t getReference, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) : ConditionalCallback<T>(FSM_KEY_NULL, cmp, ref, cb, cbtype, getReference, callbackArgs, ownsCallbackArgs) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_NONE, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMP, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVAL, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, cb_getref_t getReference) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVALREF, getReference) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, cb_getref_t getReference, bool ownsCallbackArgs) : ConditionalCallback(cmp, ref, (const void*)cb, CB_COMPVALREFARGS, getReference, callbackArgs, ownsCallbackArgs) { }
  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, cb_getref_t getReference) : ConditionalCallback(cmp, ref, cb, &callbackArgs, getReference) { }

  template <typename T> ConditionalCallback<T>::ConditionalCallback(comparators_t cmp, const T& ref, cb_getref_t getReference) : ConditionalCallback(cmp, ref, nullptr, CB_COMP, getReference) { }

  template <typename T> ConditionalCallback<T>& ConditionalCallback<T>::operator=(ConditionalCallback<T> const& other) { return ConditionalCallback<T>(other.comparator, other.reference, other.callback, other.callbacktype, other.getReference, other.callbackArgs, false); }

  template <typename T> void ConditionalCallback<T>::childCallback(bool comp, const T& val, const T& ref) { return; }
  template <typename T> const T& ConditionalCallback<T>::childReference(const T& val) { return this->reference; }

  template <typename T> void ConditionalCallback<T>::operator()(const T& val) { 
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_F("CALLOP"));
      #else
        String m = _F("Condition ");
        // if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; m += ' '; }
        if(this->key != FSM_KEY_NULL) { m += '\''; m += this->key; m += '\''; m += ' '; }
        m += _F("CallOp; ");
        if(this->disabled){
          m += _F("CB Disabled");
          // FSM_DEBUG_SERIAL.println(m.c_str());
          FSM_DEBUG_SERIAL.println(m);
          // Serial.print(">>>");
          // Serial.println(m);
        }
      #endif
    #endif
    if(this->disabled){
      return;
    }
    
    // Update the reference value
    if (this->getReference != nullptr) {
      this->reference = this->getReference(val);
      #ifdef FSM_DEBUG_SERIAL
        #ifndef FSM_DEBUG_USE_BP
          m += _F("DYN = ");
        #endif
      #endif
    } else {
      this->reference = this->childReference(val);
    }
    #ifdef FSM_DEBUG_SERIAL
      #ifndef FSM_DEBUG_USE_BP
        m += _F("Ref = ");
        m += stateToString<T>(this->reference);
        // Serial.print(">>>");
        // Serial.println(m);
        // DEBUG_JSON(m.c_str(), m.length());
        FSM_DEBUG_SERIAL.println(m);
        // delay(1);
      #endif
    #endif

    this->callOperator(val, this->reference);
  }

  template <typename T> void ConditionalCallback<T>::operator()(const T& val, const T& ref) { this->callOperator(val, ref); }

  template <typename T> void ConditionalCallback<T>::callOperator(const T& val, const T& ref) {
    bool result = Conditional<T>::compare(this->comparator, val, ref);

    if(result) this->executeCallback(val, ref);
  }

  template <typename T> void ConditionalCallback<T>::executeCallback(const T& val, const T& ref) {
    bool _ = this->invert ? false : true;

    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        String m = _F("CBEXEC (");
        if(this->callbacktype >= CB_COMP) {
          m += stateToString<bool>(_);
        }
        if(this->callbacktype >= CB_COMPVAL) {
          m += ", "; m += stateToString<T>(val);
        }
        if(this->callbacktype >= CB_COMPVALREF) {
          m += ", "; m += stateToString<T>(ref);
        }
        if(this->callbacktype >= CB_COMPVALREFARGS) {
          m += ", args";
        }
        m += ')';
        BP_JSON(m);
      #else
        String m = _F("CB Execution Args [");
        if(this->callbacktype >= CB_COMP) {
          m += _F("bool");
        }
        if(this->callbacktype >= CB_COMPVAL) {
          m += _F(", val");
        }
        if(this->callbacktype >= CB_COMPVALREF) {
          m += _F(", ref");
        }
        if(this->callbacktype >= CB_COMPVALREFARGS) {
          m += _F(", args");
        }
        m += ']';
        if(this->invert) m += _F(" (INV)");
        if(this->callback != nullptr) {
          m += _F(" @0x");
          m += String((unsigned long)this->callback, HEX);
        }
        // Serial.print(">>>");
        // Serial.println(m);
        // delay(1);
        FSM_DEBUG_SERIAL.println(m);
        // TODO: When the call stack gets too deep all hell breaks loose - @fixed by using a global static buffer
      #endif
    #endif

    if(this->callback == nullptr) {
      this->childCallback(_, val, ref);
      return;
    };
    
    // Cast void* cb fn pointer to appropriate type and call
    switch(this->callbacktype) {
      case CB_NONE:
        // Called with no args
        ((cb_none_t)this->callback)();
        break;
      case CB_COMP:
        ((cb_comp_t)this->callback)(_);
        break;
      case CB_COMPVAL:
        ((cb_compval_t)this->callback)(_, val);
        break;
      case CB_COMPVALREF:
        ((cb_compvalref_t)this->callback)(_, val, ref);
        break;
      case CB_COMPVALREFARGS:
        ((cb_compvalrefargs_t)this->callback)(_, val, ref, this->callbackArgs);
        break;
    }
  }

  template <typename T> void ConditionalCallback<T>::enable(const T& val) { this->disabled = false; this->executeCallback(val, this->reference); }

  namespace detail {
    template <typename R> struct CallbackReturnDefault {
      static R value() { return R(); }
    };

    template <> struct CallbackReturnDefault<void> {
      static void value() { }
    };

    template <typename R> struct BangBangInvoke {
      static R call(callback_type_t type, const void* fn, bool comp, const Number& val, const Number& ref, const CallbackArgs* callbackArgs) {
        switch(type) {
          case CB_NONE:
            return ((typename ConditionalCallback<Number, R>::cb_none_t)fn)();
          case CB_COMP:
            return ((typename ConditionalCallback<Number, R>::cb_comp_t)fn)(comp);
          case CB_COMPVAL:
            return ((typename ConditionalCallback<Number, R>::cb_compval_t)fn)(comp, val);
          case CB_COMPVALREF:
            return ((typename ConditionalCallback<Number, R>::cb_compvalref_t)fn)(comp, val, ref);
          case CB_COMPVALREFARGS:
            return ((typename ConditionalCallback<Number, R>::cb_compvalrefargs_t)fn)(comp, val, ref, callbackArgs);
        }
        return CallbackReturnDefault<R>::value();
      }
    };

    template <> struct BangBangInvoke<void> {
      static void call(callback_type_t type, const void* fn, bool comp, const Number& val, const Number& ref, const CallbackArgs* callbackArgs) {
        switch(type) {
          case CB_NONE:
            ((typename ConditionalCallback<Number>::cb_none_t)fn)();
            break;
          case CB_COMP:
            ((typename ConditionalCallback<Number>::cb_comp_t)fn)(comp);
            break;
          case CB_COMPVAL:
            ((typename ConditionalCallback<Number>::cb_compval_t)fn)(comp, val);
            break;
          case CB_COMPVALREF:
            ((typename ConditionalCallback<Number>::cb_compvalref_t)fn)(comp, val, ref);
            break;
          case CB_COMPVALREFARGS:
            ((typename ConditionalCallback<Number>::cb_compvalrefargs_t)fn)(comp, val, ref, callbackArgs);
            break;
        }
      }
    };

    template <typename R> struct LatchingInvoke {
      static R call(callback_type_t type, const void* fn, bool comp, const bool& val, const bool& ref, const CallbackArgs* callbackArgs) {
        switch(type) {
          case CB_NONE:
            return ((typename ConditionalCallback<bool, R>::cb_none_t)fn)();
          case CB_COMP:
            return ((typename ConditionalCallback<bool, R>::cb_comp_t)fn)(comp);
          case CB_COMPVAL:
            return ((typename ConditionalCallback<bool, R>::cb_compval_t)fn)(comp, val);
          case CB_COMPVALREF:
            return ((typename ConditionalCallback<bool, R>::cb_compvalref_t)fn)(comp, val, ref);
          case CB_COMPVALREFARGS:
            return ((typename ConditionalCallback<bool, R>::cb_compvalrefargs_t)fn)(comp, val, ref, callbackArgs);
        }
        return CallbackReturnDefault<R>::value();
      }
    };

    template <> struct LatchingInvoke<void> {
      static void call(callback_type_t type, const void* fn, bool comp, const bool& val, const bool& ref, const CallbackArgs* callbackArgs) {
        switch(type) {
          case CB_NONE:
            ((typename ConditionalCallback<bool>::cb_none_t)fn)();
            break;
          case CB_COMP:
            ((typename ConditionalCallback<bool>::cb_comp_t)fn)(comp);
            break;
          case CB_COMPVAL:
            ((typename ConditionalCallback<bool>::cb_compval_t)fn)(comp, val);
            break;
          case CB_COMPVALREF:
            ((typename ConditionalCallback<bool>::cb_compvalref_t)fn)(comp, val, ref);
            break;
          case CB_COMPVALREFARGS:
            ((typename ConditionalCallback<bool>::cb_compvalrefargs_t)fn)(comp, val, ref, callbackArgs);
            break;
        }
      }
    };
  }

  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype)
    : state(false), triggered(false), low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number, R>(CMP_LES, low, nullptr, cbtype, (double)hi < (double)lo) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype, State<R, R>* chainState)
    : state(false), triggered(false), low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number, R>(CMP_LES, low, (double)hi < (double)lo, nullptr, cbtype, chainState) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling)
    : BangBangConditional(lo, hi, (const void*)rising, (const void*)falling, CB_NONE) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, cb_none_t cb)
    : BangBangConditional(lo, hi, (const void*)cb, (const void*)cb, CB_NONE) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype)
    : BangBangConditional(lo, hi, (const void*)cb, (const void*)cb, cbtype) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype, State<R, R>* chainState)
    : BangBangConditional(lo, hi, (const void*)cb, (const void*)cb, cbtype, chainState) { }

  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype)
    : state(false), triggered(false), low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number, R>(key, CMP_LES, low, nullptr, cbtype) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype, State<R, R>* chainState)
    : state(false), triggered(false), low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number, R>(key, CMP_LES, low, nullptr, cbtype, chainState, nullptr, nullptr, false) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling)
    : BangBangConditional(key, lo, hi, (const void*)rising, (const void*)falling, CB_NONE) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t cb)
    : BangBangConditional(key, lo, hi, (const void*)cb, (const void*)cb, CB_NONE) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype)
    : BangBangConditional(key, lo, hi, (const void*)cb, (const void*)cb, cbtype) { }
  template <typename R> BangBangConditional<R>::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype, State<R, R>* chainState)
    : BangBangConditional(key, lo, hi, (const void*)cb, (const void*)cb, cbtype, chainState) { }

  template <typename R> R BangBangConditional<R>::childCallback(bool comp, const Number& val, const Number& ref) {
    this->state = (ref == this->high);
    const void* fn = this->state ? this->rising : this->falling;
    bool out = !(this->invert ^ this->state);
    if(fn == nullptr) return detail::CallbackReturnDefault<R>::value();
    return detail::BangBangInvoke<R>::call(this->callbacktype, fn, out, val, ref, this->callbackArgs);
  }

  template <typename R> const Number& BangBangConditional<R>::childReference(const Number& val) {
    if(this->state && val <= this->low) {
      this->setComparator(CMP_LES);
      this->triggered = false;
      this->state = false;
    } else if(!this->state && val >= this->high) {
      this->setComparator(CMP_GTR);
      this->triggered = false;
      this->state = true;
    }
    return this->state ? this->high : this->low;
  }

  template <typename R> void BangBangConditional<R>::callOperator(const Number& val, const Number& ref) {
    bool result = Conditional<Number>::compare(this->comparator, val, ref);
    if(!this->triggered && result) {
      this->triggered = true;
      this->executeCallback(val, ref);
    } else if(!result) {
      this->triggered = false;
    }
  }

  template <typename R> LatchingConditional<R>::LatchingConditional(const void* rising, const void* falling, callback_type_t cbtype, bool invert)
    : state(true), triggered(false), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool, R>(CMP_EQU, !invert, nullptr, cbtype, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(const void* rising, const void* falling, callback_type_t cbtype, bool invert, State<R, R>* chainState)
    : state(true), triggered(false), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool, R>(CMP_EQU, !invert, nullptr, cbtype, invert, chainState) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(cb_none_t rising, cb_none_t falling, bool invert)
    : LatchingConditional((const void*)rising, (const void*)falling, CB_NONE, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(cb_none_t cb, bool invert)
    : LatchingConditional((const void*)cb, CB_NONE, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(const void* cb, callback_type_t cbtype, bool invert)
    : LatchingConditional(cb, cb, cbtype, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState)
    : LatchingConditional(cb, cb, cbtype, invert, chainState) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(cb_comp_t rising, cb_comp_t falling, bool invert)
    : LatchingConditional((const void*)rising, (const void*)falling, CB_COMP, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(cb_comp_t cb, bool invert)
    : LatchingConditional((const void*)cb, CB_COMP, invert) { }

  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, const void* rising, const void* falling, callback_type_t cbtype, bool invert)
    : state(true), triggered(false), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool, R>(key, CMP_EQU, !invert, nullptr, cbtype, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, const void* rising, const void* falling, callback_type_t cbtype, bool invert, State<R, R>* chainState)
    : state(true), triggered(false), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool, R>(key, CMP_EQU, !invert, nullptr, cbtype, invert, chainState, nullptr, nullptr, false) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, cb_none_t rising, cb_none_t falling, bool invert)
    : LatchingConditional(key, (const void*)rising, (const void*)falling, CB_NONE, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, cb_none_t cb, bool invert)
    : LatchingConditional(key, (const void*)cb, CB_NONE, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, const void* cb, callback_type_t cbtype, bool invert)
    : LatchingConditional(key, cb, cb, cbtype, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState)
    : LatchingConditional(key, cb, cb, cbtype, invert, chainState) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, cb_comp_t rising, cb_comp_t falling, bool invert)
    : LatchingConditional(key, (const void*)rising, (const void*)falling, CB_COMP, invert) { }
  template <typename R> LatchingConditional<R>::LatchingConditional(fsm_key_t key, cb_comp_t cb, bool invert)
    : LatchingConditional(key, (const void*)cb, CB_COMP, invert) { }

  template <typename R> void LatchingConditional<R>::callOperator(const bool& val, const bool& ref) {
    bool result = Conditional<bool>::compare(this->comparator, val, ref);
    if(!this->triggered && result) {
      this->triggered = true;
      this->executeCallback(val, ref);
    } else if(!result) {
      this->triggered = false;
    }
  }

  template <typename R> R LatchingConditional<R>::childCallback(bool comp, const bool& val, const bool& ref) {
    this->state = !ref;
    this->triggered = false;
    const void* fn = val ? this->rising : this->falling;
    if(fn == nullptr) return detail::CallbackReturnDefault<R>::value();
    return detail::LatchingInvoke<R>::call(this->callbacktype, fn, comp, val, ref, this->callbackArgs);
  }

  template <typename R> const bool& LatchingConditional<R>::childReference(const bool& val) {
    (void)val;
    return this->state;
  }

};

#endif

#endif