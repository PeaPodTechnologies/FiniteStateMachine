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
        new ConditionalCallback<T>(key, cmp, ref, cb, chainState, getReference));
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

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithFlag(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Flag &callbackFlag,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T, R>(
        key, cmp, ref, cb, new CallbacksArgsFlag(callbackFlag), chainState, getReference,
        true));
  }

  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithFlag(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Flag &callbackFlag,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditionalWithFlag(this->key, cmp, ref, cb, callbackFlag,
                                  chainState, getReference);
  }
  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithVariable(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Variable &callbackVariable,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T, R>(
        key, cmp, ref, cb, new CallbackArgsVariable(callbackVariable), chainState,
        getReference, true));
  }
  template <typename T, typename R>
  ConditionalCallback<T, R> *State<T, R>::addConditionalWithVariable(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T, R>::cb_compvalrefargs_t cb,
      const Variable &callbackVariable,
      State<R, R>* chainState,
      typename ConditionalCallback<T, R>::cb_getref_t getReference) {
    return addConditionalWithVariable(this->key, cmp, ref, cb, callbackVariable,
                                      chainState, getReference);
  }

  template <typename T, typename R>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, getReference);
  }
  template <typename T, typename R>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new FlagSetCondition<T>(cmp, ref, flag, getReference));
  }

  template <typename T, typename R>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, invert, getReference);
  }
  template <typename T, typename R>
  ConditionalCallback<T> *State<T, R>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T>(key, cmp, ref, flag, invert, getReference));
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

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalWithFlag(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Flag &callbackFlag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T>(
        key, cmp, ref, cb, new CallbacksArgsFlag(callbackFlag), getReference,
        true));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalWithFlag(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Flag &callbackFlag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalWithFlag(this->key, cmp, ref, cb, callbackFlag,
                                  getReference);
  }
  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalWithVariable(
      fsm_key_t key, comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Variable &callbackVariable,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new ConditionalCallback<T>(
        key, cmp, ref, cb, new CallbackArgsVariable(callbackVariable),
        getReference, true));
  }
  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalWithVariable(
      comparators_t cmp, const T &ref,
      typename ConditionalCallback<T>::cb_compvalrefargs_t cb,
      const Variable &callbackVariable,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalWithVariable(this->key, cmp, ref, cb, callbackVariable,
                                      getReference);
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, getReference);
  }
  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag *flag,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(new FlagSetCondition<T>(cmp, ref, flag, getReference));
  }

  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      comparators_t cmp, const T &ref, Flag *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditionalSetFlag(this->key, cmp, ref, flag, invert, getReference);
  }
  template <typename T>
  ConditionalCallback<T> *State<T>::addConditionalSetFlag(
      fsm_key_t key, comparators_t cmp, const T &ref, Flag *flag, bool invert,
      typename ConditionalCallback<T>::cb_getref_t getReference) {
    return addConditional(
        new FlagSetCondition<T>(key, cmp, ref, flag, invert, getReference));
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
}; // namespace FSM

#endif
#endif
#endif