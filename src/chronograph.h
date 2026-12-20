#ifndef FSM_TIMER_H_
#define FSM_TIMER_H_

#include <state.h>
#include <comparators.h>

#define MAX_INTERVALS 64
#define INTERVAL_RESET_WINDOW 1.05
#define TWENTYFOURHRS_MILLIS ((FSM::fsm_timestamp_t)86400000)

extern const char* key_chronograph;

namespace FSM {

  class Interval {
    private:
      fsm_timestamp_t now = 0;
      fsm_timestamp_t phase = 0;
      fsm_timestamp_t delta;
    public:
      Interval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase = 0);

      fsm_timestamp_t get(void) const { return now; }
      void set(const fsm_timestamp_t& val) { now = val; }

      fsm_timestamp_t getDelta() const { return delta; }
      void setDelta(const fsm_timestamp_t& val) { delta = val; }

      fsm_timestamp_t getPhase() const { return phase; }
      void setPhase(const fsm_timestamp_t& val) { phase = val; }
  };

  template <typename R = void> class IntervalCallback : public Interval, protected ConditionalCallback<fsm_timestamp_t, R> {
    private:
      fsm_timestamp_t refholder;
    protected:
      const fsm_timestamp_t& childReference(const fsm_timestamp_t& val) override;
    public:
      IntervalCallback(const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert = false, State<R, R>* chainState = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      IntervalCallback(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert = false, State<R, R>* chainState = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);

      IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert = false, State<R, R>* chainState = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert = false, State<R, R>* chainState = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);

  };

  template <> class IntervalCallback<void> : public Interval, protected ConditionalCallback<fsm_timestamp_t> {
    private:
      fsm_timestamp_t refholder;
    protected:
      const fsm_timestamp_t& childReference(const fsm_timestamp_t& val) override;
    public:
      IntervalCallback(const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert = false, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      IntervalCallback(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert = false, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);

      IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const void* cb, callback_type_t cbtype, bool invert = false, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      IntervalCallback(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, const void* cb, callback_type_t cbtype, bool invert = false, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);

  };

  class FlagInterval : public IntervalCallback<void> {
    private:
      Flag<void>* flag;
    protected:
      void childCallback(bool comp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) override;
    public:
      FlagInterval(const fsm_timestamp_t& delta, Flag<void>* flag, bool invert = false);
      FlagInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase,  Flag<void>* flag, bool invert = false);

      FlagInterval(fsm_key_t key, const fsm_timestamp_t& delta, Flag<void>* flag, bool invert = false);
      FlagInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase,  Flag<void>* flag, bool invert = false);
  };

  template <typename R = void> class ChronoEvent : public ConditionalCallback<fsm_timestamp_t, R> {
    private:
      // Has the callback been triggered yet?
      bool triggered = false;

      fsm_timestamp_t refholder;
    protected:
      ChronoEvent(const fsm_timestamp_t& timestamp, bool invert, State<R, R>* chainState = nullptr);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, bool invert, State<R, R>* chainState = nullptr);

      void callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) override;

      const fsm_timestamp_t& childReference(const fsm_timestamp_t& val) override {
        return refholder;
      }
    public:
      ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, bool invert = false, bool ownsCallbackArgs = false);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, bool invert = false, bool ownsCallbackArgs = false);

      fsm_timestamp_t getTimestamp() const { return refholder; }
      void setTimestamp(const fsm_timestamp_t& val) { refholder = val; }

  };

  template <> class ChronoEvent<void> : public ConditionalCallback<fsm_timestamp_t> {
    private:
      // Has the callback been triggered yet?
      bool triggered = false;

      fsm_timestamp_t refholder;
    protected:
      ChronoEvent(const fsm_timestamp_t& timestamp, bool invert);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, bool invert);

      void callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) override;

      const fsm_timestamp_t& childReference(const fsm_timestamp_t& val) override {
        return refholder;
      }
    public:
      ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      ChronoEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, bool ownsCallbackArgs = false);
      ChronoEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, bool ownsCallbackArgs = false);

      fsm_timestamp_t getTimestamp() const { return refholder; }
      void setTimestamp(const fsm_timestamp_t& val) { refholder = val; }

  };

  class FlagEvent : public ChronoEvent<void> {
    private:
      Flag<void>* const flag;

      // Has the callback been triggered yet?
      bool triggered = false;
    protected:
      void callOperator(const fsm_timestamp_t& val, const fsm_timestamp_t& ref) override;
      void childCallback(bool comp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) override;
    public:
      FlagEvent(const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert = false);
      FlagEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<void>* flag, bool invert = false);
  };

  template <typename R = void> class Chronograph : protected State<fsm_timestamp_t> {
    private:
      const fsm_timestamp_t start;

      IntervalCallback<R>* intervals[MAX_INTERVALS] = { nullptr };
    public:
      Chronograph(const fsm_timestamp_t& start = 1000);

      void removeInterval(IntervalCallback<R>* interval) {
        if(interval == nullptr) return;
        for(uint8_t i = 0; i < MAX_INTERVALS; i++) {
          if(intervals[i] == interval) {
            delete intervals[i];
            intervals[i] = nullptr;
            break;
          }
        }
      }

      void removeConditional(ConditionalCallback<fsm_timestamp_t>* conditional) {
        State<fsm_timestamp_t>::removeConditional(conditional);
      }

      ConditionalCallback<fsm_timestamp_t, R>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      ConditionalCallback<fsm_timestamp_t, R>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      ConditionalCallback<fsm_timestamp_t, R>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      ConditionalCallback<fsm_timestamp_t, R>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      ConditionalCallback<fsm_timestamp_t, R>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      ConditionalCallback<fsm_timestamp_t, R>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);

      template <typename O = void> ChronoEvent<void>* addEventFlag(const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert = false);
      template <typename O = void> ChronoEvent<void>* addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert = false);
      template <typename O = void> ConditionalCallback<fsm_timestamp_t>* addEventFlag(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> ConditionalCallback<fsm_timestamp_t>* addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);

      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false, State<R, R>* chainState = nullptr);

      template <typename O = void> IntervalCallback<R>* addIntervalFlag(const fsm_timestamp_t& delta, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert = false);

      template <typename O = void> IntervalCallback<R>* addIntervalFlag(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<R>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);

      IntervalCallback<R>* addTwentyFourTimeout(const fsm_timestamp_t& delay, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);
      IntervalCallback<R>* addTwentyFourTimeout(fsm_key_t key, const fsm_timestamp_t& delay, typename ConditionalCallback<fsm_timestamp_t, R>::cb_compval_t cb, bool invert = false, State<R, R>* chainState = nullptr);

      // EXPOSE SOME PUBLIC BASE CLASS MEMBERS

      void set(const fsm_timestamp_t& val);
      fsm_timestamp_t get(void);

      // Expose toString

      String toString(void) { return Chronograph::toString(this->get()); }
      static String toString(const fsm_timestamp_t& val) { return timestampToString(val); }

      // ConditionalCallback<fsm_timestamp_t>* addCallback(void (*cb)(bool, fsm_timestamp_t));
  };

  template <> class Chronograph<void> : protected State<fsm_timestamp_t> {
    private:
      const fsm_timestamp_t start;

      IntervalCallback<>* intervals[MAX_INTERVALS] = { nullptr };
    public:
      Chronograph(const fsm_timestamp_t& start = 1000);

      void removeInterval(IntervalCallback<>* interval) {
        if(interval == nullptr) return;
        for(uint8_t i = 0; i < MAX_INTERVALS; i++) {
          if(intervals[i] == interval) {
            delete intervals[i];
            intervals[i] = nullptr;
            break;
          }
        }
      }

      void removeConditional(ConditionalCallback<fsm_timestamp_t>* conditional) {
        State<fsm_timestamp_t>::removeConditional(conditional);
      }

      ConditionalCallback<fsm_timestamp_t>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      ConditionalCallback<fsm_timestamp_t>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      ConditionalCallback<fsm_timestamp_t>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      ConditionalCallback<fsm_timestamp_t>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      ConditionalCallback<fsm_timestamp_t>* addEvent(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);
      ConditionalCallback<fsm_timestamp_t>* addEvent(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);

      template <typename O = void> ChronoEvent<void>* addEventFlag(const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert = false);
      template <typename O = void> ChronoEvent<void>* addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, Flag<O>* flag, bool invert = false);
      template <typename O = void> ConditionalCallback<fsm_timestamp_t>* addEventFlag(const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> ConditionalCallback<fsm_timestamp_t>* addEventFlag(fsm_key_t key, const fsm_timestamp_t& timestamp, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);

      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, bool invert, bool ownsCallbackArgs);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);
      IntervalCallback<void>* addInterval(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t&phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, bool invert = false);

      template <typename O = void> IntervalCallback<void>* addIntervalFlag(const fsm_timestamp_t& delta, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, Flag<O>* flag, bool invert = false);

      template <typename O = void> IntervalCallback<void>* addIntervalFlag(const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);
      template <typename O = void> IntervalCallback<void>* addIntervalFlag(fsm_key_t key, const fsm_timestamp_t& delta, const fsm_timestamp_t& phase, typename ConditionalCallback<fsm_timestamp_t>::cb_compvalrefargs_t cb, const Flag<O>& callbackFlag, bool invert = false);

      IntervalCallback<void>* addTwentyFourTimeout(const fsm_timestamp_t& delay, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);
      IntervalCallback<void>* addTwentyFourTimeout(fsm_key_t key, const fsm_timestamp_t& delay, typename ConditionalCallback<fsm_timestamp_t>::cb_compval_t cb, bool invert = false);

      // EXPOSE SOME PUBLIC BASE CLASS MEMBERS

      void set(const fsm_timestamp_t& val);
      fsm_timestamp_t get(void);

      // Expose toString

      String toString(void) { return Chronograph::toString(this->get()); }
      static String toString(const fsm_timestamp_t& val) { return timestampToString(val); }

      // ConditionalCallback<fsm_timestamp_t>* addCallback(void (*cb)(bool, fsm_timestamp_t));
  };

  extern Chronograph<void> Chronos;

};

#include <chronograph.tpp>

#endif
