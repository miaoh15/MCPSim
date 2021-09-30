本程序模拟二次电子发射测量平台，用于验证程序内部物理自行编写的物理过程在统计学上是否满足Furman模型分布为后续进一步模拟较为复杂的模型做铺垫

## 物理图像

```tex
       ___
     /     \  ---->Senstive Detector
    |       |
=================
=================
       \
        -------->Secondary Material
```

物理模型如图中所示，模型简化了测量平台，主要由两部分构成。底部是二次电子发射材料，当粒子打在该材料上面便会出发内置的二次电子发射物理过程(Furman模型)，之后上半部分是一个球壳作为探测器，探测从材料表面反射回来的二次电子，另外要求球壳探测器不会对接收得到的二次电子再次反射，并将二次电子全部吸收。粒子源设置位置较为随意，不过要求粒子源必须打在二次电子发射材料的上表面中心位置，同时也是上半部分球壳探测器的圆心位置，这样便可以根据探测器接受到粒子的座标来反推二次电子的出射方向。（也可以直接记录粒子入射探测器的动量方向，来判断二次电子出射方向）。最后该探测器通过记录数据，可以得出[SEY-入射能量]，[SEY-入射角度]，[二次电子能谱]，[二次电子角分布]这几个分布，验证模型正确性。

## 程序内容

1. 几何建模

   + 建模如图中所示，Secondary Material为圆柱形，即G4Tube。其位置摆放要使得圆柱上表面中心为World的(0,0,0)座标，方便球壳位置的摆放以及便于粒子源将粒子打在Secondary Material中心。
   + Senstive Detector为一个半球壳处于Secondary Material上方，在ConstructSDandField中设置为灵敏探测器。

2. 物理过程

   采用自己编写的二次电子发射过程

3. 粒子发射PRIMARY GENERATOR

   由于初级电子要轰击(0,0,0)这个座标点(二次电子材料中心)，可以设置粒子源距离中心距离为r，球座标下的角度分别为$\phi$，$\theta$，那么粒子源的位置便是$\vec{x}=(r\cdot cos(\theta),r\cdot sin(\theta),r\cdot cos(\phi))$，初设动量方向$\vec{p}=-\frac{\vec{x}}{\norm{\vec{x}}}$。

   + 对于[SEY-入射能量]，[SEY-入射角度]，这两种曲线的统计，可以编写多个能段，角度的batch文件批量模拟，也可以在粒子发射类PRIMARY GENERATOR中抽取均匀能量分布，角分布的粒子进行一次性计算模拟。我更倾向于后者

4. 动作类ACTION

   主要是在EndofEvent中将数据记录到TTree中

5. Hit和SD

   + Hit中需要记录二次电子或者离子的**电荷**，**动能**，**空间座标**。
   + 在SensitiveDetector中的ProcessHit函数中我们需要从Step变量中获取Hit中所需要的物理量。
     + 获取电荷`step->GetTrack()->GetDefinition()->GetPDGCharge();`。
     + 获取动能`step->GetPreStepPoint()->GetKineticEnergy();`。==这个过程有些细节不太确定，ProcessHit记录中的step中，其PreStepping到底是否是刚刚接触SD的那个节点==。
     + 获取座标`step->GetPreStepPoint()->GetPosition();`。==细节问题同上==。

