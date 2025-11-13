import subprocess
import json
import tkinter as tk
from tkinter import filedialog, messagebox, Listbox
from tkinter import ttk
import cv2
from PIL import Image, ImageTk
import os

APP_EXECUTABLE = "./app"
CONFIG_PATH   = "config.json"
OUTPUT_PATH   = "output.png"

AVAILABLE_FILTERS = [
    "blur", "g_blur", "m_blur", "b_blur",
    "canny", "thresh", "thresh_inv", "thresh_trunc", "thresh_tozero",
    "thresh_tozero_inv", "adaptive_thresh_mean",
    "adaptive_thresh_gaussian", "otsu", "triangle_thresh",
    "sobel_x", "sobel_y", "sobel_xy", "line_detection",
    "project3d", "FaceLandmarkFilter"
]


class ImageWorkbenchGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Image Processing Workbench")
        self.root.configure(bg="black")

        self.image_path = None
        self.filters = []

        # ====== Styles ======
        style = ttk.Style()
        style.theme_use("clam")

        style.configure("TLabel", background="black", foreground="white")
        style.configure("TButton", background="#444", foreground="white")
        style.configure("TCombobox", fieldbackground="black", background="black", foreground="white")

        # ====== Layout ======
        self.frame_top = tk.Frame(root, bg="black")
        self.frame_top.pack(pady=10)

        self.frame_bottom = tk.Frame(root, bg="black")
        self.frame_bottom.pack(pady=10)

        # --- Input preview ---
        ttk.Label(self.frame_top, text="Input Image").grid(row=0, column=0)
        self.input_canvas = tk.Label(self.frame_top, bg="black")
        self.input_canvas.grid(row=1, column=0, padx=10)

        # --- Filter stack ---
        ttk.Label(self.frame_top, text="Filter Stack").grid(row=0, column=1)

        self.filter_list = Listbox(self.frame_top, width=25, height=10, bg="#222", fg="white", selectbackground="#555")
        self.filter_list.grid(row=1, column=1, padx=10)

        # Dropdown / Add
        self.filter_var = tk.StringVar()
        self.filter_dropdown = ttk.Combobox(
            self.frame_top,
            textvariable=self.filter_var,
            values=AVAILABLE_FILTERS,
            state="readonly",
        )
        self.filter_dropdown.grid(row=2, column=1, pady=5)
        self.filter_dropdown.set("Select filter")

        ttk.Button(self.frame_top, text="+ Add Filter", command=self.add_filter).grid(row=3, column=1, pady=5)

        # DELETE FILTER
        ttk.Button(self.frame_top, text="- Remove Selected", command=self.remove_filter).grid(row=4, column=1, pady=5)

        # --- Apply button ---
        ttk.Button(self.frame_bottom, text="APPLY FILTERS", command=self.apply_filters).pack(pady=5)

        ttk.Label(self.frame_bottom, text="Output Image").pack()
        self.output_canvas = tk.Label(self.frame_bottom, bg="black")
        self.output_canvas.pack(pady=5)

        # Ask user to select image initially
        self.select_image()


    # --------------------------------------------------
    def select_image(self):
        path = filedialog.askopenfilename(
            title="Select image",
            filetypes=[("Images", "*.png *.jpg *.jpeg *.bmp *.tiff")],
        )
        if not path:
            return

        if not os.path.exists(path):
            messagebox.showerror("Error", "Invalid image path")
            return

        self.image_path = path
        self.show_input_image()

    # --------------------------------------------------
    def show_input_image(self):
        img = cv2.imread(self.image_path)
        img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)

        img = self.resize_for_preview(img)
        im_pil = Image.fromarray(img)
        self.tk_img_in = ImageTk.PhotoImage(im_pil)

        self.input_canvas.config(image=self.tk_img_in)

    # --------------------------------------------------
    def show_output_image(self):
        if not os.path.exists(OUTPUT_PATH):
            return

        img = cv2.imread(OUTPUT_PATH)
        img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)

        img = self.resize_for_preview(img)
        im_pil = Image.fromarray(img)
        self.tk_img_out = ImageTk.PhotoImage(im_pil)

        self.output_canvas.config(image=self.tk_img_out)

    # --------------------------------------------------
    @staticmethod
    def resize_for_preview(img, maxsize=350):
        h, w = img.shape[:2]
        scale = min(maxsize / h, maxsize / w)
        img = cv2.resize(img, (int(w * scale), int(h * scale)))
        return img

    # --------------------------------------------------
    def add_filter(self):
        f = self.filter_var.get()

        if f == "Select filter":
            messagebox.showerror("Error", "Choose a filter first")
            return

        self.filters.append(f)
        self.filter_list.insert(tk.END, f)

    # --------------------------------------------------
    def remove_filter(self):
        selection = self.filter_list.curselection()
        if not selection:
            messagebox.showerror("Error", "Select filter to remove")
            return

        idx = selection[0]
        self.filter_list.delete(idx)
        del self.filters[idx]

    # --------------------------------------------------
    def apply_filters(self):
        if not self.image_path:
            messagebox.showerror("Error", "No image selected")
            return

        cfg = {
            "image_path": self.image_path,
            "filters": self.filters,
            "output_path": OUTPUT_PATH,
        }

        with open(CONFIG_PATH, "w") as f:
            json.dump(cfg, f, indent=4)

        try:
            subprocess.run([APP_EXECUTABLE, CONFIG_PATH], check=True)
        except Exception as e:
            messagebox.showerror("Error", f"Failed to run backend:\n{e}")
            return

        self.show_output_image()


# --------------------------------------------------
if __name__ == "__main__":
    root = tk.Tk()
    app = ImageWorkbenchGUI(root)
    root.mainloop()

