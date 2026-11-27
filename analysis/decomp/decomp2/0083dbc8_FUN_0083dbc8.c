// 0083dbc8 FUN_0083dbc8 size=69

void FUN_0083dbc8(undefined4 param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  FUN_0083b58c(param_1,param_2);
  puVar3 = &LAB_0083da50;
  puVar2 = &LAB_0083da88;
  uVar4 = param_1;
  uVar1 = FUN_0083daf0();
  (**(code **)(*param_2 + 4))(param_2,"DesignSize",uVar1,puVar2,param_1,puVar3,uVar4);
  return;
}

