% fig2_costs.m - Fig. 2: yearly running cost of each system (Role C)
% Group 9: Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home
%
% Reads:  ../results/costs.dat   one row per system:
%         column 1 system number: 1 oil, 2 gas, 3 heat pump 35 C flow,
%                                 4 heat pump 55 C flow, 5 real homes H2, 6 H4
%         column 2 cost per year (GBP), column 3 energy bought, column 4 eta or SPF
% Writes: fig2_costs.png

clear

c    = load('../results/costs.dat');
cost = c(:,2);                           % the six yearly costs, GBP

figure
bar(1:2, cost(1:2), 0.6, 'FaceColor', [0.6 0.6 0.6])   % boilers in grey
hold on
bar(3:6, cost(3:6), 0.6, 'FaceColor', [0.2 0.4 0.8])   % heat pump in blue
hold off

% the cost written above each bar
for k = 1:6
    text(k, cost(k) + 0.04 * max(cost), num2str(round(cost(k))), ...
         'HorizontalAlignment', 'center', ...
         'FontSize', 8)
end

set(gca, 'XTick', 1:6, 'XTickLabel', ...
    char('Oil', 'Gas', 'HP 35', 'HP 55', 'HP H2', 'HP H4'))
axis([0.4 6.6 0 1.15 * max(cost)])
grid on
xlabel('System (HP = heat pump)')
ylabel('Running cost per year (GBP)')

set(gca, 'FontSize', 9)
set(gcf, 'PaperUnits', 'centimeters', 'PaperPosition', [0 0 8.8 6.6])
print('-dpng', '-r300', 'fig2_costs.png')
fprintf('Saved fig2_costs.png\n')
