// 00839c5c FUN_00839c5c size=99

void FUN_00839c5c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (((*(int *)(param_1 + 0xa0) != 0) && (DAT_008c5b5c == 0)) &&
     (DAT_00839cc4 == (DAT_00839cc0 & *(ushort *)(param_1 + 0x1c)))) {
    local_c = param_4;
    local_14 = param_2;
    local_10 = param_3;
    local_8 = param_3;
    FUN_0083b254(*(int *)(param_1 + 0xa0),0xb042,param_1,&local_14);
  }
  return;
}

