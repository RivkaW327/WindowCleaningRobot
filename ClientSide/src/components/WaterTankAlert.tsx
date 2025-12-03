import React from 'react';
import { AlertTriangle, Check } from 'lucide-react';
import { useRobot } from '../context/RobotContext';

const WaterTankAlert: React.FC = () => {
  const { confirmWaterRefill } = useRobot();

  return (
    <div className="w-full max-w-md mb-8 animate-fade-in-down">
      <div className="bg-yellow-50 border-l-4 border-yellow-400 p-4 rounded-lg shadow-md">
        <div className="flex">
          <div className="flex-shrink-0">
            <AlertTriangle className="h-6 w-6 text-yellow-500" aria-hidden="true" />
          </div>
          <div className="mr-3">
            <p className="text-sm text-yellow-800 font-medium">
              אחד ממיכלי המים התרוקן. מלא את המיכל ואשר להמשך עבודה.
            </p>
            <div className="mt-4">
              <button
                type="button"
                onClick={confirmWaterRefill}
                className="inline-flex items-center px-4 py-2 border border-transparent text-sm font-medium rounded-md shadow-sm text-white bg-yellow-600 hover:bg-yellow-700 focus:outline-none focus:ring-2 focus:ring-offset-2 focus:ring-yellow-500 transition-colors duration-200"
              >
                <Check className="ml-2 -mr-1 h-5 w-5" aria-hidden="true" />
                אישור מילוי
              </button>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
};

export default WaterTankAlert;