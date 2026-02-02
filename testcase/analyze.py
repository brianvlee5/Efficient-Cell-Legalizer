import sys
import os

def analyze_benchmark(file_path):
    # 統計變數
    total_cell_area = 0.0
    movable_cell_area = 0.0
    fixed_cell_area = 0.0
    
    movable_count = 0
    fixed_count = 0
    
    total_row_area = 0.0
    die_area = 0.0
    
    die_defined = False

    print(f"--- Analyzing: {os.path.basename(file_path)} ---")

    try:
        with open(file_path, 'r') as f:
            for line in f:
                parts = line.split()
                if not parts:
                    continue
                
                keyword = parts[0]

                # 1. 解析 DieSize
                if keyword == "DieSize":
                    # DieSize <llx> <lly> <urx> <ury>
                    llx, lly, urx, ury = map(float, parts[1:5])
                    die_area = (urx - llx) * (ury - lly)
                    die_defined = True

                # 2. 解析 PlacementRows (計算可放置總面積)
                elif keyword == "PlacementRows":
                    # PlacementRows <startX> <startY> <siteWidth> <siteHeight> <totalNumOfSites>
                    site_w = float(parts[3])
                    site_h = float(parts[4])
                    num_sites = int(parts[5])
                    
                    row_area = site_w * site_h * num_sites
                    total_row_area += row_area

                # 3. 解析 Alpha / Beta (忽略，不影響統計)
                elif keyword in ["Alpha", "Beta"]:
                    continue

                # 4. 解析 Cells (格式: Name x y w h Status)
                # 這裡假設如果不是關鍵字，就是 Cell 定義
                elif len(parts) >= 6:
                    # 檢查最後一個是不是 FIX 或 NOTFIX 來確認這行是 Cell
                    status = parts[-1]
                    if status not in ["FIX", "NOTFIX"]:
                        continue
                        
                    w = float(parts[3])
                    h = float(parts[4])
                    cell_area = w * h
                    
                    total_cell_area += cell_area
                    
                    if status == "FIX":
                        fixed_count += 1
                        fixed_cell_area += cell_area
                    else:
                        movable_count += 1
                        movable_cell_area += cell_area

        # --- 計算結果 ---
        total_cells = movable_count + fixed_count
        
        # 利用率計算 (通常定義: 總 Cell 面積 / 總 Row 可放置面積)
        # 如果沒有 Row 定義，則退化成 Cell 面積 / Die 面積 (較少見)
        utilization = 0.0
        if total_row_area > 0:
            utilization = (total_cell_area / total_row_area) * 100
        elif die_area > 0:
            utilization = (total_cell_area / die_area) * 100

        # --- 輸出漂亮的報告 ---
        print(f"{'Metric':<25} | {'Value':<15}")
        print("-" * 40)
        print(f"{'Total Cells':<25} | {total_cells:<15}")
        print(f"{'  - Movable':<25} | {movable_count:<15}")
        print(f"{'  - Fixed':<25} | {fixed_count:<15}")
        print(f"{'Total Cell Area':<25} | {total_cell_area:<15.0f}")
        print(f"{'Total Placeable Area':<25} | {total_row_area:<15.0f}")
        print("-" * 40)
        print(f"{'Utilization (%)':<25} | {utilization:<15.2f}%")
        print("=" * 40 + "\n")
        
        return total_cells, utilization

    except FileNotFoundError:
        print(f"Error: File '{file_path}' not found.")
    except Exception as e:
        print(f"Error parsing file: {e}")

# 使用範例：你可以直接在程式碼裡指定檔案，或用 Terminal 傳入
if __name__ == "__main__":
    # 如果你有檔案叫做 case1.txt, case2.txt
    # 可以直接改這裡，或者在終端機執行: python analyze.py input.txt
    
    if len(sys.argv) > 1:
        for f in sys.argv[1:]:
            analyze_benchmark(f)
    else:
        # 這裡放你的測試檔名
        print("Usage: python analyze.py <your_input_file>")
        # 範例測試 (把你的範例文字存成 temp.txt 測試)
        # analyze_benchmark("temp.txt")