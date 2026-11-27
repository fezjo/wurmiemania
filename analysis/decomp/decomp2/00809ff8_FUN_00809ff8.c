// 00809ff8 FUN_00809ff8 size=183

void FUN_00809ff8(byte *param_1,float10 *param_2,char param_3)

{
  byte bVar1;
  byte bVar2;
  byte *extraout_ECX;
  byte *extraout_ECX_00;
  byte *pbVar3;
  float10 fVar4;
  
  bVar2 = DAT_008c5687;
  fVar4 = (float10)0;
  FUN_0080a0af();
  bVar1 = *param_1;
  if ((bVar1 == 0x2b) || (bVar1 == 0x2d)) {
    param_1 = param_1 + 1;
  }
  FUN_0080a0ba();
  pbVar3 = extraout_ECX;
  if (*param_1 == bVar2) {
    param_1 = param_1 + 1;
    FUN_0080a0ba();
    pbVar3 = extraout_ECX_00;
  }
  if (pbVar3 != param_1) {
    if ((*param_1 & 0xdf) == 0x45) {
      param_1 = param_1 + 1;
      FUN_0080a0d6();
    }
    FUN_0080a0af();
    if (*param_1 == 0) {
      thunk_FUN_008036d0();
      if (bVar1 == 0x2d) {
        fVar4 = -fVar4;
      }
      if (param_3 == '\0') {
        *param_2 = fVar4;
      }
      else {
        *(longlong *)param_2 = (longlong)ROUND(fVar4);
      }
    }
  }
  FUN_0080a105();
  return;
}

