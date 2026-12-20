#ifndef FSM_CHRONOGRAPH_T_
#define FSM_CHRONOGRAPH_T_

namespace FSM {

  template <typename R> IntervalCallback<R>::IntervalCallback(const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
    : Interval(delta), ConditionalCallback<fsm_timestamp_t, R>(CMP_GTR, delta, cb, cbtype, invert, chainState, nullptr, callbackArgs, ownsCallbackArgs) { }

  template <typename R> IntervalCallback<R>::IntervalCallback(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
    : Interval(delta, phase), ConditionalCallback<fsm_timestamp_t, R>(CMP_GTR, delta, cb, cbtype, invert, chainState, nullptr, callbackArgs, ownsCallbackArgs) { }

  template <typename R> IntervalCallback<R>::IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
    : Interval(delta), ConditionalCallback<fsm_timestamp_t, R>(key, CMP_GTR, delta, cb, cbtype, invert, chainState, nullptr, callbackArgs, ownsCallbackArgs) { }

  template <typename R> IntervalCallback<R>::IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
    : Interval(delta, phase), ConditionalCallback<fsm_timestamp_t, R>(key, CMP_GTR, delta, cb, cbtype, invert, chainState, nullptr, callbackArgs, ownsCallbackArgs) { }

  template <typename R> const fsm_timestamp_t& IntervalCallback<R>::childReference(const fsm_timestamp_t& val) {
    if(val > (this->getDelta() + this->getPhase())) {
      this->set(val % this->getDelta());
      this->refholder = 0;
    } else {
      this->refholder = this->getDelta() + this->getPhase();
    }
    return this->refholder;
  }

  template <typename R> ChronoEvent<R>::ChronoEvent(const fsm_timestamp_t& timestamp, bool invert, State<R, R>* chainState)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(CMP_GEQ, timestamp, nullptr, CB_COMP, invert, chainState, nullptr, nullptr, false) { }

  template <typename R> ChronoEvent<R>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, bool invert, State<R, R>* chainState)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(key, CMP_GEQ, timestamp, nullptr, CB_COMP, invert, chainState, nullptr, nullptr, false) { }

  template <typename R> ChronoEvent<R>::ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert, State<R, R>* chainState)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(CMP_GEQ, timestamp, (const void*)cb, CB_COMPVAL, invert, chainState, nullptr) { }

  template <typename R> ChronoEvent<R>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert, State<R, R>* chainState)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(key, CMP_GEQ, timestamp, (const void*)cb, CB_COMPVAL, invert, chainState, nullptr) { }

  template <typename R> ChronoEvent<R>::ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState, bool invert, bool ownsCallbackArgs)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(CMP_GEQ, timestamp, (const void*)cb, CB_COMPVALREFARGS, invert, callbackArgs, chainState, nullptr, ownsCallbackArgs) { }

  template <typename R> ChronoEvent<R>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState, bool invert, bool ownsCallbackArgs)
    : refholder(timestamp), ConditionalCallback<fsm_timestamp_t, R>(key, CMP_GEQ, timestamp, (const void*)cb, CB_COMPVALREFARGS, invert, callbackArgs, chainState, nullptr, ownsCallbackArgs) { }

  template <typename R> void ChronoEvent<R>::callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
    bool result = Conditional<fsm_timestamp_t>::compare(this->comparator, val, ref);
    if(!this->triggered && result) {
      this->triggered = true;
      this->executeCallback(val, ref);
    } else if(!result) {
      this->triggered = false;
    }
  }

  // namespace detail {
  //   template <typename R> struct IntervalFactory;
  //   template <typename R> struct IntervalFactory {
  //     static IntervalCallback<R>* create(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) {
  //       return new IntervalCallback<R>(key, delta, phase, cb, cbtype, invert, chainState, callbackArgs, ownsCallbackArgs);
  //     }
  //   };

  //   template <> struct IntervalFactory<void> {
  //     static IntervalCallback<void>* create(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, State<void>* chainState, const CallbackArgs* callbackArgs, bool ownsCallbackArgs) {
  //       return new IntervalCallback<void>(key, delta, phase, cb, cbtype, invert, callbackArgs, ownsCallbackArgs);
  //     }
  //   };

  //   template <typename R> struct FlagIntervalFactory;
  //   template <typename R> struct FlagIntervalFactory {
  //     static IntervalCallback<R>* create(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag* flag, bool invert) {
  //       return new IntervalCallback<R>(key, delta, phase, nullptr, CB_COMP, invert, nullptr, nullptr, false);
  //     }
  //   };
  //   template <> struct FlagIntervalFactory<void> {
  //     static IntervalCallback<void>* create(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag* flag, bool invert) {
  //       return new FlagInterval(key, delta, phase, flag, invert);
  //     }
  //   };
  // }

  template <typename R> Chronograph<R>::Chronograph(const fsm_timestamp_t& start)
    : start(start), State<fsm_timestamp_t>(start, key_chronograph) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) this->intervals[i] = nullptr;
  }

  template <typename R> void Chronograph<R>::set(const fsm_timestamp_t& valIn) {
    fsm_timestamp_t val = valIn % TWENTYFOURHRS_MILLIS;
    fsm_timestamp_t last = State<fsm_timestamp_t>::get();
    State<fsm_timestamp_t>::set(val);
    fsm_timestamp_t delta = (val > last) ? val - last : 0;
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] != nullptr) this->intervals[i]->set(this->intervals[i]->get() + delta);
    }
  }

  template <typename R> fsm_timestamp_t Chronograph<R>::get(void) { return State<fsm_timestamp_t>::get(); }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return State<fsm_timestamp_t>::addConditional(new ChronoEvent<R>(timestamp, cb, invert, chainState));
  }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return State<fsm_timestamp_t>::addConditional(new ChronoEvent<R>(key, timestamp, cb, invert, chainState));
  }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return State<fsm_timestamp_t>::addConditional(new ChronoEvent<R>(timestamp, cb, callbackArgs, nullptr, invert, false, chainState));
  }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return State<fsm_timestamp_t>::addConditional(new ChronoEvent<R>(key, timestamp, cb, callbackArgs, nullptr, invert, false, chainState));
  }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addEvent(timestamp, cb, &callbackArgs, invert, chainState);
  }

  template <typename R> ConditionalCallback<fsm_timestamp_t, R>* Chronograph<R>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addEvent(key, timestamp, cb, &callbackArgs, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, 0, cb, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return this->addInterval(key, delta, 0, cb, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, phase, cb, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] == nullptr) {
        // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, nullptr, false);
        this->intervals[i] = new IntervalCallback<R>(key, delta, phase, (const void*)cb, CB_COMPVAL, invert, chainState, nullptr, false);
        return this->intervals[i];
      }
    }
    return nullptr;
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, 0, cb, callbackArgs, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(key, delta, 0, cb, callbackArgs, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, phase, cb, callbackArgs, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(key, delta, phase, cb, callbackArgs, invert, false, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, 0, cb, callbackArgs, invert, ownsCallbackArgs, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState) {
    return this->addInterval(key, delta, 0, cb, callbackArgs, invert, ownsCallbackArgs, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState) {
    return this->addInterval(FSM_KEY_NULL, delta, phase, cb, callbackArgs, invert, ownsCallbackArgs, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] == nullptr) {
        // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, nullptr, callbackArgs, ownsCallbackArgs);
        this->intervals[i] = new IntervalCallback<R>(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, chainState, callbackArgs, ownsCallbackArgs);
        return this->intervals[i];
      }
    }
    return nullptr;
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(delta, cb, &callbackArgs, invert, false, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(key, delta, cb, &callbackArgs, invert, false, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(delta, phase, cb, &callbackArgs, invert, false, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert, State<R, R>* chainState) {
    return this->addInterval(key, delta, phase, cb, &callbackArgs, invert, false, chainState);
  }

  template <typename R> template <typename O>
  ChronoEvent<void>* Chronograph<R>::addEventFlag(const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert) {
    return this->addEventFlag(flag->getKey(), timestamp, flag, invert);
  }

  template <typename R> template <typename O>
  ChronoEvent<void>* Chronograph<R>::addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert) {
    FlagEvent* event = new FlagEvent(key, timestamp, flag, invert);
    State<fsm_timestamp_t>::addConditional(event);
    return event;
  }

  template <typename R> template <typename O>
  ConditionalCallback<fsm_timestamp_t>* Chronograph<R>::addEventFlag(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    return this->addEventFlag(callbackFlag.getKey(), timestamp, cb, callbackFlag, invert);
  }

  template <typename R> template <typename O>
  ConditionalCallback<fsm_timestamp_t>* Chronograph<R>::addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    CallbackArgsFlag<O>* args = new CallbackArgsFlag<O>(callbackFlag);
    return State<fsm_timestamp_t>::addConditional(new ChronoEvent<R>(key, timestamp, cb, args, nullptr, invert, true));
  }


  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(const fsm_timestamp_t& delta, Flag<O>* flag, bool invert) {
    return this->addIntervalFlag(flag->getKey(), delta, 0, flag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, Flag<O>* flag, bool invert) {
    return this->addIntervalFlag(key, delta, 0, flag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert) {
    return this->addIntervalFlag(flag->getKey(), delta, phase, flag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] == nullptr) {
        // this->intervals[i] = detail::FlagIntervalFactory<R>::create(key, delta, phase, flag, invert);
        this->intervals[i] = new FlagInterval(key, delta, phase, flag, invert);
        return this->intervals[i];
      }
    }
    return nullptr;
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    return this->addIntervalFlag(callbackFlag.getKey(), delta, 0, cb, callbackFlag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    return this->addIntervalFlag(key, delta, 0, cb, callbackFlag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    return this->addIntervalFlag(callbackFlag.getKey(), delta, phase, cb, callbackFlag, invert);
  }

  template <typename R> template <typename O>
  IntervalCallback<R>* Chronograph<R>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] == nullptr) {
        CallbackArgsFlag<O>* args = new CallbackArgsFlag<O>(callbackFlag);
        // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, nullptr, args, true);
        this->intervals[i] = new IntervalCallback<R>(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, args, true);
        return this->intervals[i];
      }
    }
    return nullptr;
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addTwentyFourTimeout(const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    return this->addTwentyFourTimeout(FSM_KEY_NULL, phase, cb, invert, chainState);
  }

  template <typename R> IntervalCallback<R>* Chronograph<R>::addTwentyFourTimeout(fsm_key_t key, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert, State<R, R>* chainState) {
    for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
      if(this->intervals[i] == nullptr) {
        // this->intervals[i] = detail::IntervalFactory<R>::create(key, TWENTYFOURHRS_MILLIS, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, nullptr, false);
        this->intervals[i] = new IntervalCallback<R>(key, TWENTYFOURHRS_MILLIS, phase, (const void*)cb, CB_COMPVAL, invert, chainState, nullptr, false);
        return this->intervals[i];
      }
    }
    return nullptr;
  }

}

#endif
