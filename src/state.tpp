#ifndef FSM_STATE_H_
#error __FILE__ should only be included AFTER <state.h>
// #include <state.h>
#endif
#ifndef FSM_STATELINKER_H_
#error __FILE__ should only be included AFTER <statelinker.h>
// #include <statelinker.h>
#endif

#ifdef FSM_STATE_H_
#ifdef FSM_STATELINKER_H_

#ifndef FSM_STATE_T_
#define FSM_STATE_T_

// #error STATE.TPP

#include <debug_fsm.h>

namespace FSM {

  template <typename T, typename R> String State<T, R>::toString(const T &val) {
    return stateToString<T>(val);
  }
  template <typename T, typename R> String State<T, R>::toString(void) {
    return State<T>::toString(this->value);
  }

  template <typename T, typename R>
  State<T, R>::State(const T &value)
      : value(value), defaultValue(value), key(FSM_KEY_NULL) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     String m = _F("New State = ");
    //     m += State<T>::toString(value);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //     DEBUG_JSON(m);
    //   #endif
    // #endif
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++)
      this->conditionals[i] = nullptr;
  }
  template <typename T, typename R>
  State<T, R>::State(const T &value, fsm_key_t key)
      : value(value), defaultValue(value), key(key) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     String m = _F("New State '");
    //     m += key;
    //     m += "' = ";
    //     m += State<T>::toString(value);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //     DEBUG_JSON(m);
    //   #endif
    // #endif
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++)
      this->conditionals[i] = nullptr;
  }

  template <typename T, typename R> State<T, R>::~State() {
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++) {
      if (this->conditionals[i] != nullptr) {
        delete this->conditionals[i];
        this->conditionals[i] = nullptr;
      }
    }
  }

  template <typename T, typename R> T State<T, R>::get(void) const { return this->value; }

  template <typename T, typename R> void State<T, R>::set(const T &val) {
  #ifdef FSM_DEBUG_SERIAL
  #ifdef FSM_DEBUG_USE_BP
    BP_JSON("SETVAL " + stateToString(val));
  #else
    String m = _F("State ");
    // if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; m += '
    // '; }
    if (this->key != FSM_KEY_NULL) {
      m += '\'';
      m += this->key;
      m += '\'';
      m += ' ';
    }
    m += _F("Set: ");
    m += stateToString(val);
    m += ", ";
    m += this->numconditionals;
    m += _F(" Conditionals");
    if (this->disabled)
      m += _F(", Disabled");
    // DEBUG_JSON(m.c_str(), m.length());
    FSM_DEBUG_SERIAL.println(m);
    //
    // Serial.print(">>>");
    // Serial.println(m);

    // delay(1);
  #endif
  #endif

    this->value = val;

    if (!this->disabled) {
      for (unsigned int i = 0; i < MAX_CONDITIONALS; i++) {
        if (this->conditionals[i] == nullptr)
          continue;
        // delay(1); // Comment out to break the code
        this->conditionals[i]->operator()(val);

        // delay(1); // this too
      }
    }

    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     m = _F("End of State ");
    //     if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; m +=
    //     ' '; } m += _F("Conditionals, Caching "); m += State<T>::toString(val);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //   #endif
    // #endif
  }

  template <typename T, typename R>
  void State<T, R>::removeConditional(ConditionalCallback<T, R> *conditional) {
    if (conditional == nullptr)
      return;
    for (uint8_t i = 0; i < MAX_CONDITIONALS; i++) {
      if (conditionals[i] == conditional) {
        delete conditionals[i];
        conditionals[i] = nullptr;
        break;
      }
    }
  }

  template <typename T, typename R>
  ConditionalCallback<T, R>* State<T, R>::addConditional(ConditionalCallback<T, R> *conditional) {
    for (unsigned char i = 0; i < MAX_CONDITIONALS; i++) {
      if (this->conditionals[i] == nullptr) {
        this->conditionals[i] = conditional;
        this->numconditionals++;
        return this->conditionals[i];
      }
    }
    return nullptr;
  }

  template <typename T, typename R>
  ConditionalCallback<T, R>* State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_none_t cb, State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_none_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T, R>(key, cmp, ref, cb, chainState, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_comp_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T, R>(key, cmp, ref, cb, chainState, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_comp_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R>* State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compval_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T, R>(key, cmp, ref, cb, chainState, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R>* State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compval_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalref_t cb, State<R, R>* chainState, 
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T, R>(key, cmp, ref, cb, chainState, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalref_t cb,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const CallbackArgs *callbackArgs,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T, R>(key, cmp, ref, cb,
                                                    callbackArgs, chainState, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const CallbackArgs* callbackArgs,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, callbackArgs, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const CallbackArgs &callbackArgs,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(key, cmp, ref, cb, &callbackArgs, chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const CallbackArgs &callbackArgs,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, &callbackArgs, chainState, getReference);
  }

  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithFlag(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Flag<O> &callbackFlag,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T, R>(
        key, cmp, ref, cb, new CallbackArgsFlag<O>(callbackFlag), chainState, getReference,
        true));
  }

  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithFlag(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Flag<O> &callbackFlag,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditionalWithFlag(this->key, cmp, ref, cb, callbackFlag,
                                  chainState, getReference);
  }
  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithVariable(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Variable<O> &callbackVariable,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T, R>(
        key, cmp, ref, cb, new CallbackArgsVariable<O>(callbackVariable), chainState,
        getReference, true));
  }
  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithVariable(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Variable<O> &callbackVariable,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditionalWithVariable(this->key, cmp, ref, cb, callbackVariable,
                                      chainState, getReference);
  }

  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag<O> *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, getReference);
  }
  template <typename T, typename R> template <typename O>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag<O> *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T, O>(key, cmp, ref, flag, getReference));
  }

  template <typename T, typename R> template <typename O> 
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag<O> *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, invert, getReference);
  }
  template <typename T, typename R> template <typename O>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag<O> *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T, O>(key, cmp, ref, flag, invert, getReference));
  }

  // OTHER ARGS

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      const T &on, const T &off, typename ConditionalCallback<T, R>::cb_comp_t cb, State<R, R>* chainState) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMP, chainState);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      const T &on, const T &off,
      typename ConditionalCallback<T, R>::cb_compval_t cb, State<R, R>* chainState) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMPVAL, chainState);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      const T &on, const T &off,
      typename ConditionalCallback<T, R>::cb_compvalref_t cb, State<R, R>* chainState) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMPVALREF, chainState);
  }

  template <> inline
  ConditionalCallback<Number, bool> *State<Number, bool>::addLatchingConditional(
      fsm_key_t key, const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<bool, bool>* chainState) {
    return addConditional(new BangBangConditional<bool>(key, on, off, cb, cbtype, chainState));
  }

  template <> inline
  ConditionalCallback<Number, Number> *State<Number, Number>::addLatchingConditional(
      fsm_key_t key, const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<Number, Number>* chainState) {
    return addConditional(new BangBangConditional<Number>(key, on, off, cb, cbtype, chainState));
  }

  template <> inline
  ConditionalCallback<Number, fsm_timestamp_t> *State<Number, fsm_timestamp_t>::addLatchingConditional(
      fsm_key_t key, const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<fsm_timestamp_t, fsm_timestamp_t>* chainState) {
    return addConditional(new BangBangConditional<fsm_timestamp_t>(key, on, off, cb, cbtype, chainState));
  }

  template <> inline
  ConditionalCallback<bool, bool> *State<bool, bool>::addLatchingConditional(
      fsm_key_t key, const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<bool, bool>* chainState) {
    return addConditional(new LatchingConditional<bool>(key, cb, cbtype, (char)on < (char)off, chainState));
  }

  template <> inline
  ConditionalCallback<bool, Number> *State<bool, Number>::addLatchingConditional(
      fsm_key_t key, const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<Number, Number>* chainState) {
    return addConditional(new LatchingConditional<Number>(key, cb, cbtype, (char)on < (char)off, chainState));
  }

  template <> inline
  ConditionalCallback<bool, fsm_timestamp_t> *State<bool, fsm_timestamp_t>::addLatchingConditional(
      fsm_key_t key, const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<fsm_timestamp_t, fsm_timestamp_t>* chainState) {
    return addConditional(new LatchingConditional<fsm_timestamp_t>(key, cb, cbtype, (char)on < (char)off, chainState));
  }

  template <> inline
  ConditionalCallback<Number, bool> *State<Number, bool>::addLatchingConditional(
      const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<bool, bool>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <> inline
  ConditionalCallback<Number, Number> *State<Number, Number>::addLatchingConditional(
      const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<Number, Number>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <> inline
  ConditionalCallback<Number, fsm_timestamp_t> *State<Number, fsm_timestamp_t>::addLatchingConditional(
      const Number &on, const Number &off, const void *cb, callback_type_t cbtype,
      State<fsm_timestamp_t, fsm_timestamp_t>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <> inline
  ConditionalCallback<bool, bool> *State<bool, bool>::addLatchingConditional(
      const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<bool, bool>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <> inline
  ConditionalCallback<bool, Number> *State<bool, Number>::addLatchingConditional(
      const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<Number, Number>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <> inline
  ConditionalCallback<bool, fsm_timestamp_t> *State<bool, fsm_timestamp_t>::addLatchingConditional(
      const bool &on, const bool &off, const void *cb, callback_type_t cbtype,
      State<fsm_timestamp_t, fsm_timestamp_t>* chainState) {
    return addLatchingConditional(this->key, on, off, cb, cbtype, chainState);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T, R>::cb_comp_t cb, State<R, R>* chainState) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMP, chainState);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T, R>::cb_compval_t cb, State<R, R>* chainState) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMPVAL, chainState);
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T, R>::cb_compvalref_t cb, State<R, R>* chainState) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMPVALREF, chainState);
  }

  template <typename T, typename R> bool State<T, R>::isDisabled() { return this->disabled; }
  template <typename T, typename R> void State<T, R>::enable() { this->disabled = false; }
  template <typename T, typename R> void State<T, R>::enable(const T &val) {
    this->disabled = false;
    this->set(val);
  }
  template <typename T, typename R> void State<T, R>::disable() { this->disabled = true; }
  template <typename T, typename R> void State<T, R>::disable(const T &val) {
    this->set(val);
    this->disabled = true;
  }
  template <typename T, typename R> void State<T, R>::resume() {
    this->disabled = false;
    this->set(this->value);
  }

  // R = void SPECIALIZATION

  template <typename T> String State<T>::toString(const T &val) {
    return stateToString<T>(val);
  }
  template <typename T> String State<T>::toString(void) {
    return State<T>::toString(this->value);
  }

  template <typename T>
  State<T>::State(const T &value)
      : value(value), defaultValue(value), key(FSM_KEY_NULL) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     String m = _F("New State = ");
    //     m += State<T>::toString(value);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //     DEBUG_JSON(m);
    //   #endif
    // #endif
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++)
      this->conditionals[i] = nullptr;
  }
  template <typename T>
  State<T>::State(const T &value, fsm_key_t key)
      : value(value), defaultValue(value), key(key) {
    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     String m = _F("New State '");
    //     m += key;
    //     m += "' = ";
    //     m += State<T>::toString(value);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //     DEBUG_JSON(m);
    //   #endif
    // #endif
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++)
      this->conditionals[i] = nullptr;
  }

  template <typename T> State<T>::~State() {
    for (unsigned int i = 0; i < MAX_CONDITIONALS; i++) {
      if (this->conditionals[i] != nullptr) {
        delete this->conditionals[i];
        this->conditionals[i] = nullptr;
      }
    }
  }

  template <typename T> T State<T>::get(void) const { return this->value; }

  template <typename T> void State<T>::set(const T &val) {
  #ifdef FSM_DEBUG_SERIAL
  #ifdef FSM_DEBUG_USE_BP
    BP_JSON("SETVAL " + stateToString(val));
  #else
    String m = _F("State ");
    // if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; m += '
    // '; }
    if (this->key != FSM_KEY_NULL) {
      m += '\'';
      m += this->key;
      m += '\'';
      m += ' ';
    }
    m += _F("Set: ");
    m += stateToString(val);
    m += ", ";
    m += this->numconditionals;
    m += _F(" Conditionals");
    if (this->disabled)
      m += _F(", Disabled");
    // DEBUG_JSON(m.c_str(), m.length());
    FSM_DEBUG_SERIAL.println(m);
    //
    // Serial.print(">>>");
    // Serial.println(m);

    // delay(1);
  #endif
  #endif

    this->value = val;

    if (!this->disabled) {
      for (unsigned int i = 0; i < MAX_CONDITIONALS; i++) {
        if (this->conditionals[i] == nullptr)
          continue;
        // delay(1); // Comment out to break the code
        this->conditionals[i]->operator()(val);

        // delay(1); // this too
      }
    }

    // #ifdef DEBUG_JSON
    //   #ifdef DEBUG_USE_BP
    //     BP_JSON();
    //   #else
    //     m = _F("End of State ");
    //     if(this->key.length() > 0) { m += '\''; m += this->key; m += '\''; m +=
    //     ' '; } m += _F("Conditionals, Caching "); m += State<T>::toString(val);
    //     // DEBUG_JSON(m.c_str(), m.length());
    //   #endif
    // #endif
  }

  template <typename T>
  void State<T>::removeConditional(ConditionalCallback<T> *conditional) {
    if (conditional == nullptr)
      return;
    for (uint8_t i = 0; i < MAX_CONDITIONALS; i++) {
      if (conditionals[i] == conditional) {
        delete conditionals[i];
        conditionals[i] = nullptr;
        break;
      }
    }
  }

  template <typename T>
  ConditionalCallback<T> *
  State<T>::addConditional(ConditionalCallback<T> *conditional) {
    for (unsigned char i = 0; i < MAX_CONDITIONALS; i++) {
      if (this->conditionals[i] == nullptr) {
        this->conditionals[i] = conditional;
        this->numconditionals++;
        return this->conditionals[i];
      }
    }
    return nullptr;
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_none_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_none_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T>(key, cmp, ref, cb, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_comp_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T>(key, cmp, ref, cb, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_comp_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compval_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T>(key, cmp, ref, cb, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compval_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalref_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new ConditionalCallback<T>(key, cmp, ref, cb, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalref_t cb,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const CallbackArgs *callbackArgs,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T>(key, cmp, ref, cb,
                                                    callbackArgs, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const CallbackArgs *callbackArgs,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, callbackArgs, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const CallbackArgs &callbackArgs,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(key, cmp, ref, cb, &callbackArgs, getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditional(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const CallbackArgs &callbackArgs,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(this->key, cmp, ref, cb, callbackArgs, getReference);
  }

  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalWithFlag(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Flag<O> &callbackFlag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T>(
        key, cmp, ref, cb, new CallbackArgsFlag<O>(callbackFlag), getReference,
        true));
  }

  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalWithFlag(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Flag<O> &callbackFlag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalWithFlag(this->key, cmp, ref, cb, callbackFlag,
                                  getReference);
  }
  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalWithVariable(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Variable<O> &callbackVariable,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T>(
        key, cmp, ref, cb, new CallbackArgsVariable<O>(callbackVariable),
        getReference, true));
  }
  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalWithVariable(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Variable<O> &callbackVariable,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalWithVariable(this->key, cmp, ref, cb, callbackVariable,
                                      getReference);
  }

  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag<O> *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, getReference);
  }
  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag<O> *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T, O>(key, cmp, ref, flag, getReference));
  }

  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag<O> *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, invert, getReference);
  }
  template <typename T> template <typename O>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag<O> *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T, O>(key, cmp, ref, flag, invert, getReference));
  }

  // OTHER ARGS

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      const T &on, const T &off, typename ConditionalCallback<T>::cb_comp_t cb) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMP);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      const T &on, const T &off,
      typename ConditionalCallback<T>::cb_compval_t cb) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMPVAL);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      const T &on, const T &off,
      typename ConditionalCallback<T>::cb_compvalref_t cb) {
    return addLatchingConditional(on, off, (const void *)cb, CB_COMPVALREF);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T>::cb_comp_t cb) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMP);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T>::cb_compval_t cb) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMPVAL);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addLatchingConditional(
      fsm_key_t key, const T &on, const T &off,
      typename ConditionalCallback<T>::cb_compvalref_t cb) {
    return addLatchingConditional(key, on, off, (const void *)cb, CB_COMPVALREF);
  }

  template <typename T> bool State<T>::isDisabled() { return this->disabled; }
  template <typename T> void State<T>::enable() { this->disabled = false; }
  template <typename T> void State<T>::enable(const T &val) {
    this->disabled = false;
    this->set(val);
  }
  template <typename T> void State<T>::disable() { this->disabled = true; }
  template <typename T> void State<T>::disable(const T &val) {
    this->set(val);
    this->disabled = true;
  }
  template <typename T> void State<T>::resume() {
    this->disabled = false;
    this->set(this->value);
  }

  template <typename R> CallbackArgsVariable<R>::CallbackArgsVariable(const Variable<R>& source) : CallbackArgs((const void*)&source, ARGS_VOID_PTR), source(&source) { }

  template <typename R> bool CallbackArgsVariable<R>::get(char& out) const {
    if(this->source == nullptr) return false;
    out = (char)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(short& out) const {
    if(this->source == nullptr) return false;
    out = (short)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(int& out) const {
    if(this->source == nullptr) return false;
    out = (int)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(long& out) const {
    if(this->source == nullptr) return false;
    out = (long)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(unsigned char& out) const {
    if(this->source == nullptr) return false;
    out = (unsigned char)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(unsigned short& out) const {
    if(this->source == nullptr) return false;
    out = (unsigned short)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(unsigned int& out) const {
    if(this->source == nullptr) return false;
    out = (unsigned int)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(unsigned long& out) const {
    if(this->source == nullptr) return false;
    out = (unsigned long)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(float& out) const {
    if(this->source == nullptr) return false;
    out = (float)(double)this->source->get();
    return true;
  }

  template <typename R> bool CallbackArgsVariable<R>::get(double& out) const {
    if(this->source == nullptr) return false;
    out = (double)this->source->get();
    return true;
  }

  template <typename R> CallbackArgsFlag<R>::CallbackArgsFlag(const Flag<R>& source) : CallbackArgs((const void*)&source, ARGS_VOID_PTR), source(&source) { }

  template <typename R> bool CallbackArgsFlag<R>::get(bool& out) const {
    if(this->source == nullptr) return false;
    out = this->source->get();
    return true;
  }

  template <typename R> CallbackArgsCompound<R>::CallbackArgsCompound() : CallbackArgs(nullptr, ARGS_COMPOUND), variables(false), flags(false) { }

  template <typename R> CallbackArgsCompound<R>::~CallbackArgsCompound() {
    if(this->variableValues != nullptr) {
      delete[] this->variableValues;
      this->variableValues = nullptr;
    }
    if(this->flagValues != nullptr) {
      delete[] this->flagValues;
      this->flagValues = nullptr;
    }
    this->flagValuesCount = 0;
    this->variableValuesCount = 0;
  }

  template <typename R> bool CallbackArgsCompound<R>::get(callback_args_compound_values_t& out) const {
    const unsigned int currentFlagCount = this->flags.size();
    const unsigned int currentVariableCount = this->variables.size();

    if(currentFlagCount != this->flagValuesCount) {
      if(this->flagValues != nullptr) delete[] this->flagValues;
      this->flagValues = (currentFlagCount > 0) ? new bool[currentFlagCount] : nullptr;
      this->flagValuesCount = currentFlagCount;
    }

    if(currentVariableCount != this->variableValuesCount) {
      if(this->variableValues != nullptr) delete[] this->variableValues;
      this->variableValues = (currentVariableCount > 0) ? new Number[currentVariableCount] : nullptr;
      this->variableValuesCount = currentVariableCount;
    }

    if(currentFlagCount > 0 && this->flagValues == nullptr) return false;
    if(currentVariableCount > 0 && this->variableValues == nullptr) return false;

    for(unsigned int i = 0; i < currentFlagCount; i++) {
      Flag<R>* flag = this->flags.getByFirstOccurrence((uint8_t)i);
      if(flag == nullptr) continue;
      this->flagValues[i] = flag->get();
    }

    for(unsigned int i = 0; i < currentVariableCount; i++) {
      Variable<R>* variable = this->variables.getByFirstOccurrence((uint8_t)i);
      if(variable == nullptr) continue;
      this->variableValues[i] = variable->get();
    }

    out.flags = this->flagValues;
    out.flagCount = currentFlagCount;
    out.variables = this->variableValues;
    out.variableCount = currentVariableCount;
    return true;
  }

  template <typename R> void CallbackArgsCompound<R>::addVariable(const char* key, Variable<R>* variable, bool overwrite) {
    if(key == nullptr || variable == nullptr) return;
    this->variables.set(key, variable, overwrite);
  }

  template <typename R> void CallbackArgsCompound<R>::addFlag(const char* key, Flag<R>* flag, bool overwrite) {
    if(key == nullptr || flag == nullptr) return;
    this->flags.set(key, flag, overwrite);
  }

  template <typename R> Variable<R>* CallbackArgsCompound<R>::getVariable(const char* key) const {
    if(key == nullptr) return nullptr;
    return this->variables[key];
  }

  template <typename R> Flag<R>* CallbackArgsCompound<R>::getFlag(const char* key) const {
    if(key == nullptr) return nullptr;
    return this->flags[key];
  }

  template <> template <typename O> ConditionalCallback<Number>* State<Number>::addLatchingSetFlag(fsm_key_t key, const Number& on, const Number& off, Flag<O>* flag) {
    return addConditional(new BangBangFlagSet<O>(key, on, off, flag));
  }

  template <> template <typename O> ConditionalCallback<Number>* State<Number>::addLatchingSetFlag(const Number& on, const Number& off, Flag<O>* flag) {
    return addLatchingSetFlag(this->key, on, off, flag);
  }

  template <> template <typename O> ConditionalCallback<bool>* State<bool>::addLatchingSetFlag(fsm_key_t key, const bool& on, const bool& off, Flag<O>* flag) {
    return addConditional(new LatchingFlagSet<O>(key, flag, (char)on < (char)off));
  }

  template <> template <typename O> ConditionalCallback<bool>* State<bool>::addLatchingSetFlag(const bool& on, const bool& off, Flag<O>* flag) {
    return addLatchingSetFlag(this->key, on, off, flag);
  }

  template <typename R> Variable<R>::Variable(const Number& value) : State<Number, R>(value) { }
  template <typename R> Variable<R>::Variable(const double& value) : Variable(Number(value)) { }
  template <typename R> Variable<R>::Variable(const float& value) : Variable(Number(value)) { }
  template <typename R> Variable<R>::Variable(const long& value) : Variable(Number(value)) { }
  template <typename R> Variable<R>::Variable(const int& value) : Variable(Number((long)value)) { }
  template <typename R> Variable<R>::Variable(const unsigned long& value) : Variable(Number(value)) { }
  template <typename R> Variable<R>::Variable(const unsigned int& value) : Variable(Number((unsigned long)value)) { }

  template <typename R> Variable<R>::Variable(const Number& value, fsm_key_t key) : State<Number, R>(value, key) { }
  template <typename R> Variable<R>::Variable(const double& value, fsm_key_t key) : Variable(Number(value), key) { }
  template <typename R> Variable<R>::Variable(const float& value, fsm_key_t key) : Variable(Number(value), key) { }
  template <typename R> Variable<R>::Variable(const long& value, fsm_key_t key) : Variable(Number(value), key) { }
  template <typename R> Variable<R>::Variable(const int& value, fsm_key_t key) : Variable(Number((long)value), key) { }
  template <typename R> Variable<R>::Variable(const unsigned long& value, fsm_key_t key) : Variable(Number(value), key) { }
  template <typename R> Variable<R>::Variable(const unsigned int& value, fsm_key_t key) : Variable(Number((unsigned long)value), key) { }

  template <typename R> Flag<R>::Flag(const bool& value) : State<bool, R>(value) { }
  template <typename R> Flag<R>::Flag(fsm_key_t key) : State<bool, R>(false, key) { }
  template <typename R> Flag<R>::Flag(const bool& value, fsm_key_t key) : State<bool, R>(value, key) {}

}; // namespace FSM

#endif
#endif
#endif