// 00861470 FUN_00861470 size=188

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00861470(float *param_1,float *param_2,float param_3)

{
  int iVar1;
  float *pfVar2;
  byte bVar3;
  float10 in_ST0;
  float local_10;
  
  bVar3 = 0;
  local_10 = param_3;
  FUN_0086020c();
  if (_DAT_008c33bc <= ABS((float)in_ST0)) {
    local_10 = _DAT_0086152c / (float)in_ST0;
    param_2[3] = 0.0;
    param_2[7] = 0.0;
    param_2[0xb] = 0.0;
    param_2[0xf] = 1.0;
    FUN_00861428(param_1,param_2,&local_10);
    param_2[0xc] = -(param_2[8] * param_1[0xe] + param_2[4] * param_1[0xd] + *param_2 * param_1[0xc]
                    );
    param_2[0xd] = -(param_2[9] * param_1[0xe] +
                    param_2[5] * param_1[0xd] + param_2[1] * param_1[0xc]);
    param_2[0xe] = -(param_2[10] * param_1[0xe] +
                    param_2[6] * param_1[0xd] + param_2[2] * param_1[0xc]);
  }
  else {
    pfVar2 = (float *)&DAT_008c337c;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_2 = *pfVar2;
      pfVar2 = pfVar2 + (uint)bVar3 * -2 + 1;
      param_2 = param_2 + (uint)bVar3 * -2 + 1;
    }
  }
  return;
}

