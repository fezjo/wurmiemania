// 0080a1b4 FUN_0080a1b4 size=41

void FUN_0080a1b4(undefined *param_1,float *param_2)

{
  char cVar1;
  byte *pbVar2;
  float10 local_14;
  
  pbVar2 = FUN_00804df4(param_1);
  cVar1 = FUN_00809ff8(pbVar2,&local_14,'\0');
  if (cVar1 != '\0') {
    *param_2 = (float)local_14;
  }
  return;
}

