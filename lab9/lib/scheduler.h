#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include <functional>
#include <type_traits>

class TTaskScheduler {
public:
    using TaskId = std::size_t;


    template <class T>
    class FutureResult {
        TaskId id_;
        TTaskScheduler* owner_;

    public:
        FutureResult(TaskId id, TTaskScheduler* o) : id_(id), owner_(o) {
        }

        operator T() const {
            return owner_->template getResult<T>(id_);
        }

        TaskId id() const {
            return id_;
        }
    };


    template <class F, class A, class B, class R = std::invoke_result_t<F, A, B>>
    TaskId add(F&& f, A&& a, B&& b);


    template <class F, class A, class R = std::invoke_result_t<F, A>>
    TaskId add(F&& f, A&& a);


    template <class F, class R = std::invoke_result_t<F>>
    TaskId add(F&& f);

    template <class T>
    FutureResult<T> getFutureResult(TaskId id) {
        return FutureResult<T>(id, this);
    }

    template <class T>
    T getResult(TaskId id);

    void executeAll();

private:
    enum class Color : uint8_t { White, Gray, Black };

    struct ITask {
        virtual ~ITask() = default;
        virtual void execute(std::vector<Color>& state) = 0;
    };

    template <class R>
    struct IResultTask : ITask {
        virtual R get(std::vector<Color>& state) = 0;
    };

    template <class R, class F, class A, class B>
    struct Task final : IResultTask<R> {
        F fun_;
        A a_;
        B b_;
        std::unique_ptr<R> cached_;

        Task(F&& f, A&& a, B&& b)
            : fun_(std::forward<F>(f)), a_(std::forward<A>(a)), b_(std::forward<B>(b)), cached_(nullptr) {
        }

        void execute(std::vector<Color>& state) override {
            if (cached_) return;
            cached_ = std::make_unique<R>(fun_(a_, b_));
        }

        R get(std::vector<Color>& state) override {
            execute(state);
            return *cached_;
        }
    };


    template <class R, class F, class A>
    struct Task<R, F, A, void> final : IResultTask<R> {
        F fun_;
        A a_;
        std::unique_ptr<R> cached_;

        Task(F&& f, A&& a)
            : fun_(std::forward<F>(f)), a_(std::forward<A>(a)), cached_(nullptr) {
        }

        void execute(std::vector<Color>& state) override {
            if (cached_) return;
            cached_ = std::make_unique<R>(fun_(a_));
        }

        R get(std::vector<Color>& state) override {
            execute(state);
            return *cached_;
        }
    };


    template <class R, class F>
    struct Task<R, F, void, void> final : IResultTask<R> {
        F fun_;
        std::unique_ptr<R> cached_;

        Task(F&& f)
            : fun_(std::forward<F>(f)), cached_(nullptr) {
        }

        void execute(std::vector<Color>& state) override {
            if (cached_) return;
            cached_ = std::make_unique<R>(fun_());
        }

        R get(std::vector<Color>& state) override {
            execute(state);
            return *cached_;
        }
    };

    template <class T>
    T getResult(TaskId id, std::vector<Color>& state);

    void dfs(TaskId id, std::vector<Color>& state);

    std::vector<std::unique_ptr<ITask>> tasks_;
};


template <class F, class A, class B, class R>
TTaskScheduler::TaskId TTaskScheduler::add(F&& f, A&& a, B&& b) {
    using CleanF = std::decay_t<F>;
    using Holder = Task<R, CleanF, A, B>;
    tasks_.push_back(std::make_unique<Holder>(std::forward<F>(f), std::forward<A>(a), std::forward<B>(b)));
    return tasks_.size() - 1;
}


template <class F, class A, class R>
TTaskScheduler::TaskId TTaskScheduler::add(F&& f, A&& a) {
    using CleanF = std::decay_t<F>;
    using Holder = Task<R, CleanF, A, void>;
    tasks_.push_back(std::make_unique<Holder>(std::forward<F>(f), std::forward<A>(a)));
    return tasks_.size() - 1;
}


template <class F, class R>
TTaskScheduler::TaskId TTaskScheduler::add(F&& f) {
    using CleanF = std::decay_t<F>;
    using Holder = Task<R, CleanF, void, void>;
    tasks_.push_back(std::make_unique<Holder>(std::forward<F>(f)));
    return tasks_.size() - 1;
}

template <class T>
T TTaskScheduler::getResult(TaskId id) {
    std::vector<Color> state(tasks_.size(), Color::White);
    return getResult<T>(id, state);
}

template <class T>
T TTaskScheduler::getResult(TaskId id, std::vector<Color>& state) {
    auto* base = dynamic_cast<IResultTask<T>*>(tasks_.at(id).get());
    if (!base) throw std::runtime_error("mismatch type for task result");
    return base->get(state);
}

inline void TTaskScheduler::executeAll() {
    std::vector<Color> state(tasks_.size(), Color::White);
    for (TaskId id = 0; id < tasks_.size(); ++id)
        dfs(id, state);
}

inline void TTaskScheduler::dfs(TaskId id, std::vector<Color>& state) {
    if (state[id] == Color::Black) return;
    if (state[id] == Color::Gray)
        throw std::logic_error("cycle dependency detected");

    state[id] = Color::Gray;
    tasks_[id]->execute(state);
    state[id] = Color::Black;
}
