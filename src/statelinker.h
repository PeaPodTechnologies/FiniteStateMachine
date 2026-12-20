#ifndef FSM_STATELINKER_H_
#define FSM_STATELINKER_H_

// Class Forwarrd-Declarations (for <state.h>)
namespace FSM {
  template <typename T, typename R> class FlagSetCondition;
  template <typename R> class LatchingFlagSet;
  template <typename R> class BangBangFlagSet;
};

#include <state.h>
#include <comparators.h>
#include <number.h>

namespace FSM {

  template <typename T, typename R = void> class FlagSetCondition : public ConditionalCallback<T> {
    protected:
      Flag<R>* const flag;

      void childCallback(bool comp, const T& val, const T& ref) override;
      
    public:
      FlagSetCondition(comparators_t cmp, const T& ref, Flag<R>* flag, typename ConditionalCallback<T>::cb_getref_t getReference = nullptr);
      FlagSetCondition(comparators_t cmp, const T& ref, Flag<R>* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference = nullptr);
      FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag<R>* flag, typename ConditionalCallback<T>::cb_getref_t getReference = nullptr);
      FlagSetCondition(fsm_key_t key, comparators_t cmp, const T& ref, Flag<R>* flag, bool invert, typename ConditionalCallback<T>::cb_getref_t getReference = nullptr);
  };

  template <typename R = void> class BangBangFlagSet : public FlagSetCondition<Number, R> {
    private:
      bool state = false;

      // Has the callback been triggered yet?
      bool triggered = false;

      const Number low;
      const Number high;
    protected:
      void callOperator(const Number& val, const Number& ref) override;
      void childCallback(bool comp, const Number& val, const Number& ref) override;
      const Number& childReference(const Number& val) override;
    public:
      BangBangFlagSet(const Number& lo, const Number& hi, Flag<R>* flag);
      BangBangFlagSet(fsm_key_t key, const Number& lo, const Number& hi, Flag<R>* flag);
  };

  // Mostly useless
  template <typename R = void> class LatchingFlagSet : public FlagSetCondition<bool, R> {
    private:
      bool state = true;

      // Has the callback been triggered yet?
      bool triggered = false;
    protected:
      void callOperator(const bool& val, const bool& ref) override;
      void childCallback(bool comp, const bool& val, const bool& ref) override;
      const bool& childReference(const bool& val) override;
    public:
      explicit LatchingFlagSet(Flag<R>* flag, bool invert = false);
      LatchingFlagSet(fsm_key_t key, Flag<R>* flag, bool invert = false);
  };

  // template <typename T> class OneShotFlagReset : public FlagSetCondition<T> {
  //   private:
  //     bool triggered = false;

  //     void callOperator(T val, T ref);
  //   public:
  //     OneShotFlagSet(comparators_t cmp, T ref, Flag* flag);

  //     void operator()(T val);
  //     void operator()(T val, T ref);
  // };
};

#include <statelinker.tpp>

#endif