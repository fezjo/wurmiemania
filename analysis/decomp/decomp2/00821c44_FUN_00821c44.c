// 00821c44 FUN_00821c44 size=85

void FUN_00821c44(int *param_1,int *param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_00803d80(param_2,param_1,param_3);
  (**(code **)(*param_1 + 0x20))(param_1,param_2,0,param_2[2]);
  FUN_00821bf0((int)param_1,(int)param_2,extraout_ECX);
  FUN_00822164((int)param_2,'\x01');
  if ((*(byte *)(param_1 + 7) & 0x10) != 0) {
    FUN_00822114((int)param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),1),'\x01');
  }
  (**(code **)(*param_1 + 0x10))(param_1,param_2,0);
  return;
}

