% fig1_cop.m - Fig. 1: heat pump COP against outdoor temperature (Role B)
% Group 9: Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home
%
% Before you run it: run the C program, choose menu option 6, then set
% MATLAB's Current Folder to the matlab folder of the project.
% Reads:  ../results/cop_curve.dat  (T, COP with 35 C flow, COP with 55 C flow)
%         ../results/hourly.dat     (to find the coldest hour in Derry)
% Writes: fig1_cop.png

clear                                    % start with an empty workspace

c = load('../results/cop_curve.dat');    % a matrix: one row per temperature
h = load('../results/hourly.dat');       % 8760 rows: month day hour T q e35 e55

T     = c(:,1);                          % column 1: outdoor temperature, C
cop35 = c(:,2);                          % column 2: COP with 35 C flow
cop55 = c(:,3);                          % column 3: COP with 55 C flow
tmin  = min(h(:,4));                     % coldest hour of the year in Derry

figure
plot(T, cop35, 'b-', 'LineWidth', 1.5)   % blue solid line
hold on                                  % keep drawing on the same axes
plot(T, cop55, 'r--', 'LineWidth', 1.5)  % red dashed line
plot([-7 2 7], [3.32 4.12 4.99], 'ko', 'MarkerFaceColor', 'k')   % datasheet points
plot([tmin tmin], [1.5 5.5], 'k:')         % dotted line at the coldest hour
hold off

axis([-15 20 1.5 5.5])                     % [xmin xmax ymin ymax]
grid on
xlabel('Outdoor temperature (^\circC)')  % ^\circ draws the degree sign
ylabel('Coefficient of performance (COP)')
legend('35 ^\circC flow (underfloor)', '55 ^\circC flow (radiators)', ...
       'Datasheet (EN 14511)', 'Coldest hour in Derry', 'Location', 'southeast')

% size for one column of the IEEE report (8.8 cm wide), then save as PNG
set(gca, 'FontSize', 9)
set(gcf, 'PaperUnits', 'centimeters', 'PaperPosition', [0 0 8.8 6.6])
print('-dpng', '-r300', 'fig1_cop.png')
fprintf('Saved fig1_cop.png (coldest hour in Derry: %.2f C)\n', tmin)
