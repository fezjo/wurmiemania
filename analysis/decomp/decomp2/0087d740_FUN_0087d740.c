// 0087d740 FUN_0087d740 size=390

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_0087d740(int *param_1,float *param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  float10 in_ST0;
  float10 fVar5;
  float10 in_ST2;
  float10 in_ST3;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38 [3];
  float local_2c [3];
  int local_20;
  float local_1c [3];
  
  FUN_0087d618(param_1);
  local_48 = (float)in_ST0;
  FUN_008601dc();
  if (*(char *)(param_2 + 6) == '\0') {
    FUN_00861a10();
    local_48 = (float)in_ST2;
  }
  else if (*(char *)(param_2 + 6) == '\x01') {
    in_ST3 = in_ST2;
  }
  else {
    FUN_00804914("Assertion failure");
    in_ST3 = in_ST2;
  }
  FUN_0085fe48(param_2,(float *)PTR_DAT_008c3f20,local_38);
  FUN_008601dc();
  if (in_ST3 < _DAT_0087d914) {
    FUN_0085fe48(param_2,(float *)PTR_DAT_008c3ec0,local_38);
  }
  FUN_0085fe48(param_2,local_38,local_2c);
  FUN_00860220(local_38);
  FUN_00860220(local_2c);
  piVar1 = FUN_008700e0((int *)PTR_PTR_0086ffa0,'\x01',extraout_ECX);
  local_3c = 0.2991993;
  fVar5 = _DAT_0087d920 * (float10)local_48;
  iVar4 = 0;
  uVar2 = extraout_ECX_00;
  do {
    local_20 = iVar4;
    FUN_00861770(&local_44,&local_40,uVar2,(float)fVar5,(float)iVar4 * local_3c);
    FUN_0085fce0(local_38,local_2c,local_1c,local_40,local_44);
    FUN_0086a888((int *)piVar1[1],local_1c);
    iVar3 = (iVar4 + 1) % 0x15;
    FUN_0086aad8((int *)piVar1[2],iVar4,iVar3);
    uVar2 = extraout_ECX_01;
    if (*(char *)((int)param_2 + 0x19) != '\0') {
      FUN_0086ab10((int *)piVar1[3],0x15,iVar4,iVar3);
      uVar2 = extraout_ECX_02;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != 0x15);
  if (*(char *)((int)param_2 + 0x19) != '\0') {
    FUN_0086a824((int *)piVar1[1],(undefined4 *)PTR_DAT_008c3f90);
  }
  return piVar1;
}

