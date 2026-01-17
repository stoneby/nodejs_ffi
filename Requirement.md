函数名称
输入参数
输出参数/返回值

AGA10_Init ()
无
返回 int 状态码，成功时为
AGA10_INITIALIZED
AGA10_UnInit()
无
返回int，释放内部对象后返回0
SOS(AGA10STRUCT*)
指向 AGAI0STRUCT 结构体的指针
返回声速 dsos（m/s）：同时将计算结果填充到结构体中
Crit(AGA10STRUCT*, double)
指向 AGA18STRUCT 的指针，膨胀室气体速度
dPlenumVelocity
返回临界流量因子 dcstar；同时更新结构体中所有热力学参数

remote ubuntu
root@119.29.75.65
131344qq!

call by js env from nodejs.
