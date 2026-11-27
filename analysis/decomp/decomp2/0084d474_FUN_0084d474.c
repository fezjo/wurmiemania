// 0084d474 FUN_0084d474 size=130

undefined4 FUN_0084d474(int *param_1)

{
  HMENU pHVar1;
  char *pcVar2;
  int iVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  char local_204 [512];
  
  pcVar2 = local_204 + 0x200;
  local_204[0] = '\0';
  if (param_1[0xe] != 0) {
    pHVar1 = (HMENU)(**(code **)(*param_1 + 0x34))();
    FUN_0084d3d4(pHVar1,extraout_EDX,extraout_ECX,(int)pcVar2);
  }
  if (param_1[0xf] != 0) {
    pcVar2 = FUN_00804df4((undefined *)param_1[0xf]);
    iVar3 = FUN_008093c4(pcVar2,local_204);
    if (iVar3 == 0) {
      return 0;
    }
  }
  FUN_00804ba4(param_1 + 0xf,local_204,0x200);
  return 1;
}

