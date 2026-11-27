// 00861750 FUN_00861750 size=16

void FUN_00861750(undefined1 (*param_1) [10],undefined1 (*param_2) [10],undefined4 param_3,
                 undefined1 param_4 [10])

{
  undefined1 auVar1 [10];
  undefined1 auVar2 [10];
  
  auVar1 = (undefined1  [10])fcos(param_4);
  auVar2 = (undefined1  [10])fsin(param_4);
  *param_2 = auVar1;
  *param_1 = auVar2;
  return;
}

