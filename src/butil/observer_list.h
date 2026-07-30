// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_OBSERVER_LIST_H__
#define BUTIL_OBSERVER_LIST_H__

#include <algorithm>
#include <limits>
#include <vector>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/memory/weak_ptr.h"

///////////////////////////////////////////////////////////////////////////////
//
// OVERVIEW:
//
//   A container for a list of observers.  Unlike a normal STL vector or list,
//   this container can be modified during iteration without invalidating the
//   iterator.  So, it safely handles the case of an observer removing itself
//   or other observers from the list while observers are being notified.
//
// TYPICAL USAGE:
//
//   class MyWidget {
//    public:
//     ...
//
//     class Observer {
//      public:
//       virtual void OnFoo(MyWidget* w) = 0;
//       virtual void OnBar(MyWidget* w, int x, int y) = 0;
//     };
//
//     void AddObserver(Observer* obs) {
//       observer_list_.AddObserver(obs);
//     }
//
//     void RemoveObserver(Observer* obs) {
//       observer_list_.RemoveObserver(obs);
//     }
//
//     void NotifyFoo() {
//       FOR_EACH_OBSERVER(Observer, observer_list_, OnFoo(this));
//     }
//
//     void NotifyBar(int x, int y) {
//       FOR_EACH_OBSERVER(Observer, observer_list_, OnBar(this, x, y));
//     }
//
//    private:
//     ObserverList<Observer> observer_list_;
//   };
//
//
///////////////////////////////////////////////////////////////////////////////

template <typename ObserverType>
class ObserverListThreadSafe;

template <class ObserverType>
class ObserverListBase
    : public butil::SupportsWeakPtr<ObserverListBase<ObserverType> > {
 public:
  // Enumeration of which observers are notified.
  enum NotificationType {
    // Specifies that any observers added during notification are notified.
    // This is the default type if non type is provided to the constructor.
    NOTIFY_ALL,

    // Specifies that observers added while sending out notification are not
    // notified.
    NOTIFY_EXISTING_ONLY
  };

  // An iterator class that can be used to access the list of observers.  See
  // also the FOR_EACH_OBSERVER macro defined below.
  class Iterator {
   public:
    Iterator(ObserverListBase<ObserverType>& list)
        : list_(list.AsWeakPtr()),
          index_(0),
          max_index_(list.type_ == NOTIFY_ALL ?
                     std::numeric_limits<size_t>::max() :
                     list.observers_.size()) { __builtin_trap() /* STUB: not implemented */; }

    ~Iterator() { __builtin_trap() /* STUB: not implemented */; }

    ObserverType* GetNext() { __builtin_trap() /* STUB: not implemented */; }

   private:
    butil::WeakPtr<ObserverListBase<ObserverType> > list_;
    size_t index_;
    size_t max_index_;
  };

  ObserverListBase() : notify_depth_(0), type_(NOTIFY_ALL) { __builtin_trap() /* STUB: not implemented */; }
  explicit ObserverListBase(NotificationType type)
      : notify_depth_(0), type_(type) { __builtin_trap() /* STUB: not implemented */; }

  // Add an observer to the list.  An observer should not be added to
  // the same list more than once.
  void AddObserver(ObserverType* obs) { __builtin_trap() /* STUB: not implemented */; }

  // Remove an observer from the list if it is in the list.
  void RemoveObserver(ObserverType* obs) { __builtin_trap() /* STUB: not implemented */; }

  bool HasObserver(ObserverType* observer) const { __builtin_trap() /* STUB: not implemented */; }

  void Clear() { __builtin_trap() /* STUB: not implemented */; }

 protected:
  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  void Compact() { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend class ObserverListThreadSafe<ObserverType>;

  typedef std::vector<ObserverType*> ListType;

  ListType observers_;
  int notify_depth_;
  NotificationType type_;

  friend class ObserverListBase::Iterator;

  DISALLOW_COPY_AND_ASSIGN(ObserverListBase);
};

template <class ObserverType, bool check_empty = false>
class ObserverList : public ObserverListBase<ObserverType> {
 public:
  typedef typename ObserverListBase<ObserverType>::NotificationType
      NotificationType;

  ObserverList() { __builtin_trap() /* STUB: not implemented */; }
  explicit ObserverList(NotificationType type)
      : ObserverListBase<ObserverType>(type) { __builtin_trap() /* STUB: not implemented */; }

  ~ObserverList() { __builtin_trap() /* STUB: not implemented */; }

  bool might_have_observers() const { __builtin_trap() /* STUB: not implemented */; }
};

#define FOR_EACH_OBSERVER(ObserverType, observer_list, func)               \
  do {                                                                     \
    if ((observer_list).might_have_observers()) {                          \
      ObserverListBase<ObserverType>::Iterator                             \
          it_inside_observer_macro(observer_list);                         \
      ObserverType* obs;                                                   \
      while ((obs = it_inside_observer_macro.GetNext()) != NULL)           \
        obs->func;                                                         \
    }                                                                      \
  } while (0)

#endif  // BUTIL_OBSERVER_LIST_H__
