#include <chronograph.h>
#include <debug_fsm.h>
#include <state.h>
#include <comparators.h>

const char* key_chronograph = {"Chronograph"};
FSM::Chronograph<void> FSM::Chronos = FSM::Chronograph<void>();

using namespace FSM;

Interval::Interval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase)
  : now(delta), phase(phase % delta), delta(delta) { }

IntervalCallback<void>::IntervalCallback(const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
  : Interval(delta), ConditionalCallback<fsm_timestamp_t>(CMP_GTR, delta, cb, cbtype, invert, nullptr, callbackArgs, ownsCallbackArgs) { }

IntervalCallback<void>::IntervalCallback(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
  : Interval(delta, phase), ConditionalCallback<fsm_timestamp_t>(CMP_GTR, delta, cb, cbtype, invert, nullptr, callbackArgs, ownsCallbackArgs) { }

IntervalCallback<void>::IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
  : Interval(delta), ConditionalCallback<fsm_timestamp_t>(key, CMP_GTR, delta, cb, cbtype, invert, nullptr, callbackArgs, ownsCallbackArgs) { }

IntervalCallback<void>::IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert, const CallbackArgs* callbackArgs, bool ownsCallbackArgs)
  : Interval(delta, phase), ConditionalCallback<fsm_timestamp_t>(key, CMP_GTR, delta, cb, cbtype, invert, nullptr, callbackArgs, ownsCallbackArgs) { }

const fsm_timestamp_t& IntervalCallback<void>::childReference(const fsm_timestamp_t& val) {
  if(val > (this->getDelta() + this->getPhase())) {
    this->set(val % this->getDelta());
    this->refholder = 0;
  } else {
    this->refholder = this->getDelta() + this->getPhase();
  }
  return this->refholder;
}

FlagInterval::FlagInterval(const fsm_timestamp_t& delta, Flag<void>* flag, bool invert)
  : flag(flag), IntervalCallback<void>(delta, nullptr, CB_COMP, invert) { }

FlagInterval::FlagInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<void>* flag, bool invert)
  : flag(flag), IntervalCallback<void>(delta, phase, nullptr, CB_COMP, invert) { }

FlagInterval::FlagInterval(fsm_key_t key, const fsm_timestamp_t& delta, Flag<void>* flag, bool invert)
  : flag(flag), IntervalCallback<void>(key, delta, nullptr, CB_COMP, invert) { }

FlagInterval::FlagInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<void>* flag, bool invert)
  : flag(flag), IntervalCallback<void>(key, delta, phase, nullptr, CB_COMP, invert) { }

void FlagInterval::childCallback(bool comp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
  this->flag->set(comp);
}

ChronoEvent<void>::ChronoEvent(const fsm_timestamp_t& timestamp, bool invert)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(CMP_GEQ, timestamp, invert) { }

ChronoEvent<void>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, bool invert)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(key, CMP_GEQ, timestamp, invert) { }

ChronoEvent<void>::ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(CMP_GEQ, timestamp, cb, invert) { }

ChronoEvent<void>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(key, CMP_GEQ, timestamp, cb, invert) { }

ChronoEvent<void>::ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(CMP_GEQ, timestamp, cb, invert, callbackArgs, nullptr, ownsCallbackArgs) { }

ChronoEvent<void>::ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs)
  : refholder(timestamp), ConditionalCallback<fsm_timestamp_t>(key, CMP_GEQ, timestamp, cb, invert, callbackArgs, nullptr, ownsCallbackArgs) { }

void ChronoEvent<void>::callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
  bool result = Conditional<fsm_timestamp_t>::compare(this->comparator, val, ref);
  if(!this->triggered && result) {
    this->triggered = true;
    this->executeCallback(val, ref);
  } else if(!result) {
    this->triggered = false;
  }
}

FlagEvent::FlagEvent(const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert)
  : flag(flag), ChronoEvent<void>(timestamp, invert) { }

FlagEvent::FlagEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert)
  : flag(flag), ChronoEvent<void>(key, timestamp, invert) { }

void FlagEvent::callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
  bool result = Conditional<fsm_timestamp_t>::compare(this->comparator, val, ref);
  if(!this->triggered && result) {
    this->triggered = true;
    this->executeCallback(val, ref);
  } else if(!result) {
    this->triggered = false;
  }
}

void FlagEvent::childCallback(bool comp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
  this->flag->set(comp);
}

Chronograph<void>::Chronograph(const fsm_timestamp_t& start)
  : start(start), State<fsm_timestamp_t>(start, key_chronograph) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) this->intervals[i] = nullptr;
}

void Chronograph<void>::set(const fsm_timestamp_t& valIn) {
  fsm_timestamp_t val = valIn % TWENTYFOURHRS_MILLIS;
  fsm_timestamp_t last = State<fsm_timestamp_t>::get();
  State<fsm_timestamp_t>::set(val);
  fsm_timestamp_t delta = (val > last) ? val - last : 0;
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] != nullptr) this->intervals[i]->set(this->intervals[i]->get() + delta);
  }
}

fsm_timestamp_t Chronograph<void>::get(void) { return State<fsm_timestamp_t>::get(); }

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return State<fsm_timestamp_t>::addConditional(new ChronoEvent<void>(timestamp, cb, invert));
}

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return State<fsm_timestamp_t>::addConditional(new ChronoEvent<void>(key, timestamp, cb, invert));
}

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return State<fsm_timestamp_t>::addConditional(new ChronoEvent<void>(timestamp, cb, callbackArgs, invert, false));
}

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return State<fsm_timestamp_t>::addConditional(new ChronoEvent<void>(key, timestamp, cb, callbackArgs, invert, false));
}

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addEvent(timestamp, cb, &callbackArgs, invert);
}

ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addEvent(key, timestamp, cb, &callbackArgs, invert);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return this->addInterval(FSM_KEY_NULL, delta, 0, cb, invert);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return this->addInterval(key, delta, 0, cb, invert);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return this->addInterval(FSM_KEY_NULL, delta, phase, cb, invert);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] == nullptr) {
      // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, nullptr, false);
      this->intervals[i] = new IntervalCallback<void>(key, delta, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, false);
      return this->intervals[i];
    }
  }
  return nullptr;
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return this->addInterval(FSM_KEY_NULL, delta, 0, cb, callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return this->addInterval(key, delta, 0, cb, callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return this->addInterval(FSM_KEY_NULL, delta, phase, cb, callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert) {
  return this->addInterval(key, delta, phase, cb, callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs) {
  return this->addInterval(FSM_KEY_NULL, delta, 0, cb, callbackArgs, invert, ownsCallbackArgs);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs) {
  return this->addInterval(key, delta, 0, cb, callbackArgs, invert, ownsCallbackArgs);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs) {
  return this->addInterval(FSM_KEY_NULL, delta, phase, cb, callbackArgs, invert, ownsCallbackArgs);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] == nullptr) {
      // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, nullptr, callbackArgs, ownsCallbackArgs);
      this->intervals[i] = new IntervalCallback<void>(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, callbackArgs, ownsCallbackArgs);
      return this->intervals[i];
    }
  }
  return nullptr;
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addInterval(delta, cb, &callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addInterval(key, delta, cb, &callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addInterval(delta, phase, cb, &callbackArgs, invert, false);
}

IntervalCallback<void>* Chronograph<void>::addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert) {
  return this->addInterval(key, delta, phase, cb, &callbackArgs, invert, false);
}

template <typename O>
ChronoEvent<void>* Chronograph<void>::addEventFlag(const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert) {
  return this->addEventFlag(flag->getKey(), timestamp, flag, invert);
}

template <typename O>
ChronoEvent<void>* Chronograph<void>::addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert) {
  FlagEvent* event = new FlagEvent(key, timestamp, flag, invert);
  State<fsm_timestamp_t>::addConditional(event);
  return event;
}

template <typename O>
ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEventFlag(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  return this->addEventFlag(callbackFlag.getKey(), timestamp, cb, callbackFlag, invert);
}

template <typename O>
ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  CallbackArgsFlag<O>* args = new CallbackArgsFlag<O>(callbackFlag);
  return State<fsm_timestamp_t>::addConditional(new ChronoEvent<void>(key, timestamp, cb, args, invert, true));
}


template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(const fsm_timestamp_t& delta, Flag<O>* flag, bool invert) {
  return this->addIntervalFlag(flag->getKey(), delta, 0, flag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, Flag<O>* flag, bool invert) {
  return this->addIntervalFlag(key, delta, 0, flag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert) {
  return this->addIntervalFlag(flag->getKey(), delta, phase, flag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] == nullptr) {
      // this->intervals[i] = detail::FlagIntervalFactory<R>::create(key, delta, phase, flag, invert);
      this->intervals[i] = new FlagInterval(key, delta, phase, flag, invert);
      return this->intervals[i];
    }
  }
  return nullptr;
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  return this->addIntervalFlag(callbackFlag.getKey(), delta, 0, cb, callbackFlag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  return this->addIntervalFlag(key, delta, 0, cb, callbackFlag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  return this->addIntervalFlag(callbackFlag.getKey(), delta, phase, cb, callbackFlag, invert);
}

template <typename O>
IntervalCallback<void>* Chronograph<void>::addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] == nullptr) {
      CallbackArgsFlag<O>* args = new CallbackArgsFlag<O>(callbackFlag);
      // this->intervals[i] = detail::IntervalFactory<R>::create(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, nullptr, args, true);
      this->intervals[i] = new IntervalCallback<void>(key, delta, phase, (const void*)cb, CB_COMPVALREFARGS, invert, args, true);
      return this->intervals[i];
    }
  }
  return nullptr;
}

IntervalCallback<void>* Chronograph<void>::addTwentyFourTimeout(const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  return this->addTwentyFourTimeout(FSM_KEY_NULL, phase, cb, invert);
}

IntervalCallback<void>* Chronograph<void>::addTwentyFourTimeout(fsm_key_t key, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert) {
  for(unsigned int i = 0; i < MAX_INTERVALS; i++) {
    if(this->intervals[i] == nullptr) {
      // this->intervals[i] = detail::IntervalFactory<R>::create(key, TWENTYFOURHRS_MILLIS, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, nullptr, false);
      this->intervals[i] = new IntervalCallback<void>(key, TWENTYFOURHRS_MILLIS, phase, (const void*)cb, CB_COMPVAL, invert, nullptr, false);
      return this->intervals[i];
    }
  }
  return nullptr;
}

template ChronoEvent<void>* Chronograph<void>::addEventFlag<void>(const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert);
template ChronoEvent<void>* Chronograph<void>::addEventFlag<void>(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert);
template ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEventFlag<void>(const fsm_timestamp_t& timestamp, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);
template ConditionalCallback<fsm_timestamp_t>* Chronograph<void>::addEventFlag<void>(fsm_key_t key, const fsm_timestamp_t& timestamp, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);

template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(const fsm_timestamp_t& delta, Flag<void>* flag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(fsm_key_t key, const fsm_timestamp_t& delta, Flag<void>* flag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<void>* flag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<void>* flag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(const fsm_timestamp_t& delta, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(fsm_key_t key, const fsm_timestamp_t& delta, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);
template IntervalCallback<void>* Chronograph<void>::addIntervalFlag<void>(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<void>& callbackFlag, bool invert);