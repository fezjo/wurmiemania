// 0084db64 FUN_0084db64 size=26

void FUN_0084db64(int param_1,int param_2)

{
  int iVar1;
  
  if ((param_2 != 0) &&
     (iVar1 = *(int *)(*(int *)(param_1 + 0x34) + 0x68), iVar1 == *(int *)(param_2 + 0x34))) {
    FUN_00849e90(*(int **)(param_1 + 0x34),0,iVar1);
  }
  return;
}

