#include <wx/wx.h>
#include <array>

const int GRID_SIZE = 4;
const int CELL_SIZE = 80;  // ~0.8 inches at 96 DPI
const int PADDING = 10;

class GridPanel : public wxPanel {
public:
    std::array<std::array<int, GRID_SIZE>, GRID_SIZE> grid{};

    GridPanel(wxWindow* parent) : wxPanel(parent) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &GridPanel::OnPaint, this);

        // Sample data
        grid[0][0] = 2;
        grid[0][1] = 4;
        grid[1][0] = 8;
        grid[1][1] = 16;
        grid[2][2] = 128;
        grid[3][3] = 2048;
    }

    void OnPaint(wxPaintEvent& event) {
        wxPaintDC dc(this);

        wxFont font(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
        dc.SetFont(font);

        for (int row = 0; row < GRID_SIZE; row++) {
            for (int col = 0; col < GRID_SIZE; col++) {
                int x = PADDING + col * (CELL_SIZE + PADDING);
                int y = PADDING + row * (CELL_SIZE + PADDING);

                // Draw cell background
                dc.SetBrush(wxBrush(wxColour(200, 200, 200)));
                dc.SetPen(wxPen(wxColour(100, 100, 100), 2));
                dc.DrawRectangle(x, y, CELL_SIZE, CELL_SIZE);

                // Draw number if non-zero
                int value = grid[row][col];
                if (value > 0) {
                    wxString text = wxString::Format("%d", value);
                    wxSize textSize = dc.GetTextExtent(text);
                    int textX = x + (CELL_SIZE - textSize.GetWidth()) / 2;
                    int textY = y + (CELL_SIZE - textSize.GetHeight()) / 2;
                    dc.DrawText(text, textX, textY);
                }
            }
        }
    }
};

class MainFrame : public wxFrame {
public:
    MainFrame() : wxFrame(nullptr, wxID_ANY, "Grid",
                          wxDefaultPosition, wxDefaultSize,
                          wxDEFAULT_FRAME_STYLE) {
        int windowSize = PADDING + GRID_SIZE * (CELL_SIZE + PADDING);
        SetMinClientSize(wxSize(windowSize, windowSize));

        new GridPanel(this);
    }
};

class MyApp : public wxApp {
public:
    bool OnInit() override {
        MainFrame* frame = new MainFrame();
        frame->Show();
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);
