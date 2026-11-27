// 00887bbc FUN_00887bbc size=92

void FUN_00887bbc(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008861a0);
  if ((char)uVar1 != '\0') {
    param_1[0x28] = param_2[0x28];
    FUN_00874174((int *)param_1[0x29],(undefined4 *)(param_2[0x29] + 0x18));
    *(char *)(param_1 + 0x2a) = (char)param_2[0x2a];
    (**(code **)(*param_1 + 0x34))(param_1,param_1);
  }
  FUN_0087ffb8(param_1,param_2);
  return;
}

