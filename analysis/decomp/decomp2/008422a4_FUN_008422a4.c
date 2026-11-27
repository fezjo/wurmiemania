// 008422a4 FUN_008422a4 size=97

bool FUN_008422a4(int param_1,HWND param_2,int param_3,int param_4)

{
  bool bVar1;
  BOOL BVar2;
  bool bVar3;
  int local_10;
  int local_c;
  int local_8;
  
  bVar3 = false;
  local_8 = param_3;
  bVar1 = FUN_00846d98(param_1);
  if ((bVar1) && (param_2 != *(HWND *)(param_1 + 0x6c))) {
    FUN_00842308(param_1);
    *(HWND *)(param_1 + 0x6c) = param_2;
    FUN_008420d8(param_2,local_8,param_4,&local_10);
    BVar2 = ImageList_DragEnter(*(HWND *)(param_1 + 0x6c),local_10,local_c);
    bVar3 = BVar2 != 0;
  }
  return bVar3;
}

