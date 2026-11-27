// 00818d08 FUN_00818d08 size=122

void FUN_00818d08(undefined *param_1,HMODULE param_2,undefined4 *param_3)

{
  LPCSTR lpName;
  HRSRC pHVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_a0 [128];
  undefined4 uVar4;
  LPCSTR lpType;
  
  if (param_2 == (HMODULE)0x0) {
    param_2 = DAT_008c5664;
  }
  lpType = &DAT_0000000a;
  lpName = FUN_00804df4(param_1);
  pHVar1 = FindResourceA(param_2,lpName,lpType);
  if (pHVar1 == (HRSRC)0x0) {
    return;
  }
  piVar2 = FUN_0081c430((int *)PTR_PTR_0081744c,'\x01',param_2,&DAT_0000000a,param_1);
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_a0 + 0x80;
  uVar3 = FUN_0081bbdc((int)piVar2,(int *)*param_3);
  *param_3 = uVar3;
  *in_FS_OFFSET = uVar4;
  FUN_00803b84(piVar2);
  return;
}

