import  pandas as pd
import  matplotlib.pyplot as plt

df = pd.read_csv('./build/response.csv')

plt.figure(figsize=(9,5))
plt.plot(df["time"], df[" underdamped"], label="Underdamped (zeta=0.25)")
plt.plot(df["time"], df[" critical"], label="Critically Damped (zeta=1.0)")
plt.plot(df["time"], df[" overdamped"], label="Overdamped (zeta=1.25)")
plt.axhline(0.25, color='gray', linestyle='--', label="Steady-State (F/k = 0.25)")

plt.title("Mass-Spring-Damper System Step Response")
plt.xlabel("Time (s)")
plt.ylabel("Position x(t)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("step_response.png", dpi=150)
print("Plot saved as step_response.png")