// 00853640 FUN_00853640 size=68

void FUN_00853640(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_1c = *param_3;
  uStack_18 = param_3[1];
  uStack_14 = param_3[2];
  uStack_10 = param_3[3];
  iVar1 = param_1[0xc];
  iVar2 = param_1[0x28];
  FUN_008398c0(param_1,param_2,&local_1c);
  if (((param_1[0xc] != 0) && (iVar1 == param_1[0xc])) && (iVar2 != param_1[0x28])) {
    FUN_0083de28((int)param_1);
  }
  return;
}

