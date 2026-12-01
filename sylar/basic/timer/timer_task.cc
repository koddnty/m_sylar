#include "timer_task.hpp"

#include "timer.hpp"


namespace m_sylar {


Task<bool> TimeTask::runner() {
    bool rt = true;
    if(m_is_canceled == false) {
        rt = true;
    }
    if(m_condition) {
        if(co_await m_condition(shared_from_this())) {
            co_await m_main_cb(shared_from_this());
        }
        else if(m_condition_cb) {
            co_await m_condition_cb(shared_from_this());
        }
        rt = true;
    }
    else {
        co_await m_main_cb(shared_from_this());
        rt = true;
    }
    next();
    co_return rt;
}

void TimeTask::restart() {
    if (!m_is_canceled) {
        return;
    }
    m_is_canceled = false;
    TimeManager::getInstance()->addTimer(shared_from_this());
}

uint64_t TimeTask::next() {
    if(m_is_cycle) {
         m_execute_ms += m_intreval_ms;
    }
    else {
        m_execute_ms = 0;
    }
    return m_execute_ms;
}




}
