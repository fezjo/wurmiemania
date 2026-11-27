// 00827308 FUN_00827308 size=60

void FUN_00827308(int *param_1,int *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  
  uVar3 = *(undefined4 *)(*param_1 + 0x30);
  uVar2 = *(undefined4 *)(*param_1 + 0x44);
  piVar4 = param_1;
  uVar1 = FUN_008272b0();
  (**(code **)(*param_2 + 8))(param_2,&DAT_0082734c,uVar1,uVar2,param_1,uVar3,piVar4);
  return;
}

