// 0084232c FUN_0084232c size=67

bool FUN_0084232c(int param_1,int param_2,int param_3)

{
  bool bVar1;
  BOOL BVar2;
  int local_14;
  int local_10;
  
  bVar1 = FUN_00846d98(param_1);
  if (bVar1) {
    FUN_008420d8(*(HWND *)(param_1 + 0x6c),param_2,param_3,&local_14);
    BVar2 = ImageList_DragMove(local_14,local_10);
    bVar1 = BVar2 != 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

