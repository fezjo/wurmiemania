// 008421e4 FUN_008421e4 size=70

bool FUN_008421e4(int *param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  HIMAGELIST himlTrack;
  
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    param_1[0x1e] = param_2;
    param_1[0x1c] = param_3;
    param_1[0x1d] = param_4;
    himlTrack = (HIMAGELIST)FUN_00846ed4(param_1);
    ImageList_BeginDrag(himlTrack,param_2,param_3,param_4);
    *(undefined1 *)((int)param_1 + 0x6a) = 1;
  }
  return bVar1;
}

