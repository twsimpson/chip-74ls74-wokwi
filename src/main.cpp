// For information and examples see:
// https://docs.wokwi.com/chips-api/getting-started

#include "wokwi-api.h"
#include <array>
#include <cstdint>
#include <cstdio>

class ChipState
{
private:
  pin_t m_clr1, m_clr2;
  pin_t m_d1, m_d2;
  pin_t m_clk1, m_clk2;
  pin_t m_pr1, m_pr2;
  pin_t m_q1, m_q2;
  pin_t m_nq1, m_nq2;

public:
  ChipState() noexcept
    : m_clr1{pin_init("CLR1", INPUT)},
      m_clr2{pin_init("CLR2", INPUT)},
      m_d1{pin_init("D1", INPUT)},
      m_d2{pin_init("D2", INPUT)},
      m_clk1{pin_init("CLK1", INPUT)},
      m_clk2{pin_init("CLK2", INPUT)},
      m_pr1{pin_init("PR1", INPUT)},
      m_pr2{pin_init("PR2", INPUT)},
      m_q1{pin_init("Q1", OUTPUT_LOW)},
      m_q2{pin_init("Q2", OUTPUT_LOW)},
      m_nq1{pin_init("NQ1", OUTPUT_HIGH)},
      m_nq2{pin_init("NQ2", OUTPUT_HIGH)}
  {
    const pin_watch_config_t clr_pin_watch_config{
      .user_data = this,
      .edge = FALLING,
      .pin_change = [](void* user_data, pin_t pin, std::uint32_t) static noexcept -> void
      {
        auto& self = *static_cast<ChipState*>(user_data);
        if (pin == self.m_clr1)
        {
          pin_write(self.m_q1, LOW);
          pin_write(self.m_nq1, HIGH);
        }
        else
        {
          pin_write(self.m_q2, LOW);
          pin_write(self.m_nq2, HIGH);
        }
      }
    };
    pin_watch(m_clr1, &clr_pin_watch_config);
    pin_watch(m_clr2, &clr_pin_watch_config);
    const pin_watch_config_t pr_pin_watch_config{
      .user_data = this,
      .edge = FALLING,
      .pin_change = [](void* user_data, pin_t pin, std::uint32_t) static noexcept -> void
      {
        auto& self = *static_cast<ChipState*>(user_data);
        if (pin == self.m_clr1)
        {
          pin_write(self.m_q1, HIGH);
          pin_write(self.m_nq1, LOW);
        }
        else
        {
          pin_write(self.m_q2, HIGH);
          pin_write(self.m_nq2, LOW);
        }
      }
    };
    pin_watch(m_pr1, &pr_pin_watch_config);
    pin_watch(m_pr2, &pr_pin_watch_config);
    const pin_watch_config_t clk_pin_watch_config{
      .user_data = this,
      .edge = RISING,
      .pin_change = [](void* user_data, pin_t pin, std::uint32_t) static noexcept -> void
      {
        auto& self = *static_cast<ChipState*>(user_data);
        if (pin == self.m_clk1)
        {
          if (pin_read(self.m_clr1) == LOW || pin_read(self.m_pr1) == LOW)
          {
            return;
          }
          std::uint32_t value = pin_read(self.m_d1);
          pin_write(self.m_q1, value);
          value = value == LOW ? HIGH : LOW;
          pin_write(self.m_nq1, value);
        }
        else
        {
          if (pin_read(self.m_clr2) == LOW || pin_read(self.m_pr2) == LOW)
          {
            return;
          }
          std::uint32_t value = pin_read(self.m_d2);
          pin_write(self.m_q2, value);
          value = value == LOW ? HIGH : LOW;
          pin_write(self.m_nq2, value);
        }
      }
    };
    pin_watch(m_clk1, &clk_pin_watch_config);
    pin_watch(m_clk2, &clk_pin_watch_config);
    if (pin_read(m_clr1) != LOW && pin_read(m_pr1) == LOW)
    {
      pin_write(m_q1, HIGH);
      pin_write(m_nq1, LOW);
    }
    if (pin_read(m_clr2) != LOW && pin_read(m_pr2) == LOW)
    {
      pin_write(m_q2, HIGH);
      pin_write(m_nq2, LOW);
    }
  }
};

void chip_init()
{
  static_cast<void>(new ChipState());
  std::puts("Online!");
}
