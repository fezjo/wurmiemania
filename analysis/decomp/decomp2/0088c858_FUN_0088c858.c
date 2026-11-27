// 0088c858 FUN_0088c858 size=56

void FUN_0088c858(int param_1,uint param_2,undefined4 param_3)

{
  float local_18 [4];
  
  if (param_2 != *(uint *)(param_1 + 0x34)) {
    FUN_0088c540(param_2,local_18,param_3,*(float *)(param_1 + 0x48));
    FUN_0085f9e4((undefined4 *)(param_1 + 0x3c),local_18);
    *(uint *)(param_1 + 0x34) = param_2;
    glColor4fv();
  }
  return;
}

